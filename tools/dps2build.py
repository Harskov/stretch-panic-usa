#!/usr/bin/env python3
"""dps2build.py — the build graph of this decompilation: how splat's linker script becomes
build.ninja, and how the rebuilt executable is checked against the original. It is ONE
module shared by the public repository's configure.py and the maintainer's pipeline (the
PS2 pack's build verb imports it from its public template), so the build a contributor runs
and the build every change is verified with cannot drift apart. Standard library only.

One source tree builds every supported version of the game. The primary version splits
into asm/ and builds into build/; a sibling version (another region or revision) splits
into asm/<id>/ and builds into build/<id>/, its symbols named after the primary's
(config/<SERIAL>/symbol_addrs.txt maps each to the sibling's address). Before a sibling
compiles a C file, `vsrc` writes the file as that version sees it: its INCLUDE_ASM paths
pointed at asm/<id>/, and every `#if`/`#ifdef` on a VERSION_<ID> macro resolved, because
mwccgap reads INCLUDE_ASM lines as text and would otherwise take the other version's
assembly too.

What it knows, each learned the hard way (the maintainer's K1/K2):
  * splat's linker script says SUBALIGN(16); both assemblers' .text carry sh_addralign 16,
    so every input section would be padded to 16 and a function whose size is not a
    multiple of 16 would shift the rest of the image: patch_subalign() rewrites it to 4
  * splat 0.50 lists `<name>.bss.s.o` for a bss subsegment but writes no .s:
    missing_bss_stubs() writes `.section .bss` + `.space <bss_size>`
  * splat names a C subsegment's object `<name>.c.o` whatever the source's extension; a
    `.cp` source is C++ (CodeWarrior picks the front end from the extension) and is built
    with `-Cpp_exceptions off`: source_for_object() resolves it
  * a C file carrying INCLUDE_ASM (a translation unit with functions not yet matched) is
    compiled through mwccgap, which compiles the C with nops in place of each INCLUDE_ASM
    function and transplants the assembled function back (github.com/mkst/mwccgap)
  * the check compares the LOADED IMAGE (every PT_LOAD segment's file bytes at its
    address), not the ELF container, whose section headers and .comment differ
  * a game built with ee-gcc (GCC 2.9x for the Emotion Engine; the compiler id starts with
    `ee-gcc`) has the same graph with another compile line: ee_gcc_prefix(), and for a C
    file carrying INCLUDE_ASM the file `eeunit` writes, where each such line is a file-scope
    asm statement that ee-gcc's own assembler reads. mwccgap patches CodeWarrior objects and
    takes no part in it
"""

import hashlib
import json
import os
import re
import shlex
import struct
import subprocess
import sys
from importlib.util import find_spec
from pathlib import Path

CPP_SUFFIXES = (".cp", ".cpp", ".cc")
CPP_FLAGS = ["-Cpp_exceptions", "off"]
SUBALIGN_RE = re.compile(r"SUBALIGN\((\d+)\)")
BSS_SUB_RE = re.compile(r"^\s*-\s*\[\s*(0x[0-9A-Fa-f]+)\s*,\s*bss\s*,\s*([A-Za-z0-9_./-]+)\s*\]", re.M)
BSS_SIZE_RE = re.compile(r"^\s*bss_size:\s*(0x[0-9A-Fa-f]+)", re.M)
INCLUDE_ASM_RE = re.compile(r"^\s*INCLUDE_ASM\s*\(", re.M)


class BuildError(Exception):
    pass


def patch_subalign(ld_path, value=4):
    """Rewrite SUBALIGN(N) in splat's linker script to SUBALIGN(value); returns the number of
    directives rewritten (0 when already patched)."""
    ld_path = Path(ld_path)
    text = ld_path.read_text(encoding="utf-8")
    new, _n = SUBALIGN_RE.subn(lambda m: f"SUBALIGN({value})" if int(m.group(1)) != value else m.group(0), text)
    changed = sum(1 for m in SUBALIGN_RE.finditer(text) if int(m.group(1)) != value)
    if changed:
        ld_path.write_text(new, encoding="utf-8")
    return changed


def objects_from_ld(ld_text):
    """Every build/<path>.o the linker script mentions."""
    return sorted(set(re.findall(r"(build/[^\s()*]+\.o)\b", ld_text)))


def source_for_object(root, obj, build_root="build"):
    """(source path, is_cpp) for <build_root>/<path>.o: a `.c` object whose `.c` is absent but whose
    `.cp`/`.cpp`/`.cc` exists is C++."""
    src = obj[len(build_root) + 1:-2]
    if src.endswith(".c") and not (Path(root) / src).is_file():
        for suf in CPP_SUFFIXES:
            alt = src[:-2] + suf
            if (Path(root) / alt).is_file():
                return alt, True
    # a C++ translation unit is src/<seg>/<unit>.cpp, splat's `cpp` segment (round 23, WP2)
    return src, Path(src).suffix.lower() in CPP_SUFFIXES


def missing_bss_stubs(root, yaml_text, ld_text, build_root="build"):
    """Write the `.s` splat did not for a bss subsegment; returns the paths written. Raises
    BuildError when several are missing and their sizes cannot be told apart."""
    root = Path(root)
    missing = [o for o in objects_from_ld(ld_text) if o.endswith(".bss.s.o") and not (root / o[len(build_root) + 1:-2]).is_file()]
    if not missing:
        return []
    sizes, subs = BSS_SIZE_RE.findall(yaml_text), BSS_SUB_RE.findall(yaml_text)
    if len(missing) != 1 or len(sizes) != 1 or len(subs) != 1:
        raise BuildError(f"{len(missing)} bss subsegment file(s) missing after splat "
                         f"({', '.join(o[len('build/'):-2] for o in missing)}) but the YAML has {len(subs)} bss "
                         f"subsegment(s) and {len(sizes)} bss_size: the size of each reservation is ambiguous")
    src = root / missing[0][len(build_root) + 1:-2]
    src.parent.mkdir(parents=True, exist_ok=True)
    src.write_text(f".section .bss\n.space {sizes[0]}\n", encoding="utf-8")
    return [str(src.relative_to(root)).replace("\\", "/")]


def uses_include_asm(path):
    try:
        return bool(INCLUDE_ASM_RE.search(Path(path).read_text(encoding="utf-8", errors="replace")))
    except OSError:
        return False


# mwccgap (github.com/mkst/mwccgap, MIT) at the pinned commit 147598b, and the three fixes this
# project applies to it after checkout (v2 jump-table labels, v3 the temporary file, v4 the placeholders) (round 23, WP2, 08-wp2-migrate-fate-unlimited-codes-jp.txt):
# when it copies an included function's .text relocations into the unit's object it keeps each
# relocation symbol's section index from the assembled object, and only .rodata relocations are
# repointed. A global label inside the function -- a `jlabel` that a jump table in another object
# names -- then sits in an unrelated section of the unit, and every branch to it overflows at the
# link ("relocation truncated to fit: R_MIPS_PC16 against `.L00171D50'"). The fix repoints such a
# symbol to the function's own section, as the .rodata path already does.
MWCCGAP_COMMIT = "147598b36b198f267e80adbe04dd5804d070dbb3"
MWCCGAP_PY_SHA256 = "21a5723e16ff68202be24285e4c11bdd5b32f76d0c80a5fc8cca7774cf87392d"  # mwccgap/mwccgap.py at that commit
_GAP_FIX = [
    # the assembled .text by identity: TextSection.from_section does not carry the section name,
    # and mwccgap's section list includes the NULL header, so its position is the ELF index
    ("        asm_functions = assembled_elf.get_functions()\n",
     "        asm_functions = assembled_elf.get_functions()\n"
     "        asm_text_shndx = next((k for k, s in enumerate(assembled_elf.sections) if asm_functions and s is asm_functions[0]), None)  # dps2 fix v2\n"),
    ("                if has_text and i == 0:\n                    force = False\n                else:\n                    force = True\n",
     "                if has_text and i == 0:\n                    force = False\n"
     "                    # dps2 fix v2 (round 23): a global label inside the included function keeps the\n"
     "                    # assembled object's section index otherwise; branches to it overflow at link\n"
     "                    if symbol.bind != 0 and asm_text_shndx is not None and symbol.st_shndx == asm_text_shndx:\n"
     "                        symbol.st_shndx = text_section_index\n"
     "                else:\n                    force = True\n"),
]


# Fix v3 (run 2026-09-28-018-tu-migrate, F-1): step 3 of process_c_file writes its temporary C
# file beside the unit (dir=c_file.parent) and deletes it on close. On the Cowork mount, the
# runtime until 2026-09-30, a delete was refused ("[Errno 1] Operation not permitted"), so every
# INCLUDE_ASM unit failed there; the round-23 experiments ran only in VM scratch. The file goes to the system temp directory, where
# the compiler's own temporary objects already go; every header a unit includes resolves through
# `-i include`, so the directory of the temporary source changes no include lookup.
_GAP_FIX_V3 = [
    ('    with tempfile.NamedTemporaryFile(suffix=".c", dir=c_file.parent) as temp_c_file:\n        temp_c_file.write(',
     '    with tempfile.NamedTemporaryFile(suffix=".c") as temp_c_file:  # dps2 fix v3: not beside the unit (the mount refuses the delete)\n        temp_c_file.write('),
]


# Fix v4: for an INCLUDE_ASM function mwccgap compiles `asm void f() { nop ... }`, one nop per instruction, and then writes the
# assembled function over the nops, so only the length of that code is used. At -O4 the compiler's time over it grows with
# the cube of the length: 4,000 nops took 23 s, and one unit of Fate/Unlimited Codes 50 s. At level 0 the same object comes
# out in 0.01 s; `push` and `pop` leave the unit's own functions at the pinned flags.
MWCCGAP_PREPROCESSOR_SHA256 = "2f57f88c512f43938bf5bc8ba50daa4f4e4d3706ff1a599939272d99056f418d"  # mwccgap/preprocessor.py at that commit
_GAP_FIX_V4 = ('            c_lines.extend([f"asm void {function_name}() {{", *nops, "}"])\n',
               '            c_lines.extend(["#pragma push", "#pragma optimization_level 0", f"asm void {function_name}() {{", *nops, "}", "#pragma pop"])  # dps2 fix v4\n')


INCLUDE_FILE_RE = re.compile(r'^\s*INCLUDE_(?:ASM|RODATA)\s*\(\s*"([^"]+)"\s*,\s*([A-Za-z_]\w*)\s*\)', re.M)
LOCAL_INCLUDE_RE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)


def local_headers(root, src, include_dirs=("include",)):
    """Every local header a C source includes (`#include "..."`), resolved against its own folder and then include/,
    followed through the headers it includes: repo-relative paths, sorted. An object depends on them: a header edit changes
    every unit that includes it."""
    root = Path(root)
    base_root = root.resolve()
    seen, todo = set(), [root / src]
    while todo:
        p = todo.pop()
        try:
            text = p.read_text(encoding="utf-8", errors="replace")
        except OSError:
            continue
        for inc in LOCAL_INCLUDE_RE.findall(text):
            for base in (p.parent, *(root / d for d in include_dirs)):
                q = (base / inc).resolve()
                if q.is_file():
                    try:
                        rel = q.relative_to(base_root).as_posix()
                    except ValueError:
                        break
                    if rel not in seen:
                        seen.add(rel)
                        todo.append(q)
                    break
    return sorted(seen)


def asm_stamp(root, src, stamp, asm_root="asm"):
    """The stamp (repo-relative) of the .s files a source's INCLUDE_ASM / INCLUDE_RODATA lines name (pointed at `asm_root`
    for a sibling release): their sha256s, written only when one changed; None for a source that names none. splat rewrites
    every .s at each split, so a file's own time says nothing, and an object listing them would be rebuilt at every build;
    the stamp moves only when an included function's assembly did. A callee's rename changes its callers' `jal`, and the
    object compiled before it still called the old name at the link (fate run 2026-10-16-032 F-3)."""
    root = Path(root)
    text = (root / src).read_text(encoding="utf-8", errors="replace")
    rows = []
    for folder, name in INCLUDE_FILE_RE.findall(text):
        if asm_root != "asm" and folder.startswith("asm/"):
            folder = asm_root + folder[3:]
        f = root / folder / f"{name}.s"
        rows.append(f"{hashlib.sha256(f.read_bytes()).hexdigest() if f.is_file() else 'missing'}  {folder}/{name}.s")
    if not rows:
        return None
    body = "\n".join(rows) + "\n"
    sp = root / stamp
    if not sp.is_file() or sp.read_text(encoding="utf-8") != body:
        sp.parent.mkdir(parents=True, exist_ok=True)
        sp.write_text(body, encoding="utf-8")
    return stamp


def patch_mwccgap(root):
    """Apply the fixes above to a checkout of mwccgap at MWCCGAP_COMMIT: 'patched', or 'already'
    when they are in place. A checkout that carries the earlier fixes gets the later ones on top.
    BuildError when a file is not the pinned one (it is not written)."""
    done = [_patch_gap_placeholders(root), _patch_gap_relocations(root)]
    return "patched" if "patched" in done else "already"


def _patch_gap_placeholders(root):
    p = Path(root) / "mwccgap" / "preprocessor.py"
    t = p.read_text(encoding="utf-8")
    if "dps2 fix v4" in t:
        return "already"
    old, new = _GAP_FIX_V4
    if hashlib.sha256(t.encode("utf-8")).hexdigest() != MWCCGAP_PREPROCESSOR_SHA256 or t.count(old) != 1:
        raise BuildError(f"{p} is not mwccgap {MWCCGAP_COMMIT[:7]}'s; the placeholder fix does not apply")
    _write_whole(p, t.replace(old, new, 1))
    return "patched"


def _write_whole(p, text):
    """The file written beside its place and renamed into it: another build may be reading it."""
    tmp = p.with_name(f".{p.name}.{os.getpid()}.tmp")
    tmp.write_text(text, encoding="utf-8")
    os.replace(tmp, p)


def _patch_gap_relocations(root):
    p = Path(root) / "mwccgap" / "mwccgap.py"
    t = p.read_text(encoding="utf-8")
    if "dps2 fix v3" in t:
        return "already"
    if "dps2 fix v2" not in t:
        if hashlib.sha256(t.encode("utf-8")).hexdigest() != MWCCGAP_PY_SHA256 or any(t.count(old) != 1 for old, _new in _GAP_FIX):
            raise BuildError(f"{p} is not mwccgap {MWCCGAP_COMMIT[:7]}'s; the jump-table label fix does not apply")
        for old, new in _GAP_FIX:
            t = t.replace(old, new, 1)
    if any(t.count(old) != 1 for old, _new in _GAP_FIX_V3):
        raise BuildError(f"{p} is not mwccgap {MWCCGAP_COMMIT[:7]}'s; the temp-file fix does not apply")
    for old, new in _GAP_FIX_V3:
        t = t.replace(old, new, 1)
    _write_whole(p, t)
    return "patched"


def splat_command(python, yaml_path):
    """The split's command. splat builds one large object graph and keeps it to the end, and Python's cycle collector scans it
    again and again without finding anything to free: without it a split takes 6 % less time at the same peak memory."""
    return [str(python), "-c", "import gc, runpy, sys; gc.disable(); sys.argv = ['splat', 'split', sys.argv[1]]; runpy.run_module('splat', run_name='__main__')",
            str(yaml_path)]


ACC_OPERAND_RE = re.compile(r"(?<![$\w])ACC(?=\s*(?:,|$))")
# The VU0 special registers Q, I and R are bare in the same sources (`vdiv Q, $vf0w, $vf2x`,
# `vaddq.x $vf1, $vf0, Q`), which GNU as rejects as well; rewritten on VU0 instructions only.
VU_SPECIAL_OPERAND_RE = re.compile(r"(?<![$\w])([QIR])(?=\s*(?:,|$))")
VU_INSN_RE = re.compile(r"\*/\s+v\w")


# ---- a split that can stay: splat takes 30 to 80 s on a large game, and most builds follow a change it does not read

def split_reads(yaml_path):
    """{"key", "sources"}: what a split under this YAML reads, asked of splat itself; in a process of its own (`split-reads`), since
    splat keeps its state. The key covers the YAML without its comments, the original, the symbol and relocation files it names, the
    files of splat, spimdisasm and rabbitizer, and this module. `sources` has, for each source file of a C or C++ piece, the three
    lists splat takes from it (CommonSegC.scan and split read nothing else): the names it defines (only those splat can hold a symbol
    for: one of the symbol files, or one that ends in an address), the functions its INCLUDE_ASM lines name and the symbols its
    INCLUDE_RODATA lines name; null for a file that is not there, true for a hand-written file that is."""
    from splat.scripts import split
    from splat.segtypes.common.c import CommonSegC
    from splat.util import conf, options

    def installed(package):
        root = Path(find_spec(package).origin).parent
        files = [p for p in root.parent.glob(package + "*") if p.is_file()]                  # a compiled module beside the folder
        for folder, dirs, names in os.walk(root):
            dirs[:] = [d for d in dirs if d != "__pycache__"]
            files += [Path(folder) / n for n in names]
        return sorted(f"{p.relative_to(root.parent)}|{p.stat().st_size}|{p.stat().st_mtime_ns}" for p in files)

    def pieces(segments):
        for s in segments:
            yield s
            yield from pieces(getattr(s, "subsegments", None) or [])
    config = conf.load([Path(yaml_path)])
    o = options.opts
    given = {m.group(1) for p in o.symbol_addrs_paths if p.is_file() for m in re.finditer(r"^\s*([^\s=/]+)\s*=", p.read_text(encoding="utf-8"), re.M)}
    sources = {}
    for s in pieces(split.initialize_segments(config["segments"])):
        p = s.out_path() if isinstance(s, CommonSegC) or s.type == "hasm" else None         # a hand-written file is written once and then left alone
        if p is not None:
            sources[str(p)] = (p.is_file() or None) if s.type == "hasm" else [
                sorted(n for n in CommonSegC.get_funcs_defined_in_c(p) if n in given or re.fullmatch(r"\w*_[0-9A-Fa-f]{6,}\w*", n)),
                sorted(CommonSegC.get_global_asm_funcs(p)), sorted(CommonSegC.get_global_asm_rodata_syms(p))] if p.is_file() else None
    files = [o.target_path, *o.symbol_addrs_paths, *o.reloc_addrs_paths]
    doc = {"python": sys.version, "tools": [installed(n) for n in ("splat", "spimdisasm", "rabbitizer")], "code": hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
           "yaml": [ln for ln in Path(yaml_path).read_text(encoding="utf-8").splitlines() if not ln.startswith("#")],
           "files": [[str(p), hashlib.sha256(p.read_bytes()).hexdigest() if p.is_file() else None] for p in files]}
    return {"key": hashlib.sha256(json.dumps(doc, sort_keys=True).encode()).hexdigest(), "sources": sources}


def ask_split_reads(python, root, yaml_path):
    """split_reads() from the Python that has splat; {} when it cannot tell, and the split then runs."""
    try:
        cp = subprocess.run([str(python), str(Path(__file__).resolve()), "split-reads", str(yaml_path)], cwd=root, timeout=120, stdin=subprocess.DEVNULL,
                            capture_output=True, text=True)
        return json.loads(cp.stdout.splitlines()[-1]) if cp.returncode == 0 else {}
    except (OSError, ValueError, IndexError, subprocess.TimeoutExpired):
        return {}


def split_covers(last, now):
    """Did the split that read the sources `last` leave every file that a split reading `now` would write? splat writes one file for
    each function an INCLUDE_ASM line names, whatever else the source holds, so a function that has been written in C since only
    leaves its file unused. Its own definition may differ too (it is a function of the text either way); any other
    name that a source gained or lost could mark another symbol as defined, and the split runs."""
    if last is None or last.keys() != now.keys():
        return False
    for path, new in now.items():
        old = last[path]
        if not (isinstance(new, list) and isinstance(old, list)):
            if new != old:
                return False
            continue
        was = set(old[1])
        if not set(new[1]) <= was or new[2] != old[2] or set(new[0]) - was != set(old[0]) - was:
            return False
    return True


def split_state(root, asm_root, siblings, files):
    """A hash of what a finished split left: every file under its assembly folder by name, size and time (`siblings`: the folders of
    the other versions inside it), and `files` (the linker script, the lists of undefined names, the macros) by content."""
    root, top, out = Path(root), Path(root) / asm_root, []
    for folder, dirs, names in os.walk(top):
        if Path(folder) == top:
            dirs[:] = [d for d in dirs if d not in siblings]
        for n in names:
            p = os.path.join(folder, n)
            try:
                st = os.stat(p)
            except OSError:
                continue
            out.append(f"{os.path.relpath(p, root)}|{st.st_size}|{st.st_mtime_ns}")
    for p in map(Path, files):
        out.append(f"{os.path.relpath(p, root)}|{hashlib.sha256(p.read_bytes()).hexdigest() if p.is_file() else '-'}")
    return hashlib.sha256("\n".join(sorted(out)).encode("utf-8", "surrogateescape")).hexdigest()


def split_stands(stamp, reads, state):
    """Are the last split's files (`stamp`, the split.json written when it was finished) there still, and those that splat would write again?"""
    try:
        last = json.loads(Path(stamp).read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return False
    return bool(reads) and last.get("key") == reads["key"] and split_covers(last.get("sources"), reads["sources"]) and last.get("state") == state()


def _fix_vu_operands(ln):
    ln = ACC_OPERAND_RE.sub("$ACC", ln)
    if VU_INSN_RE.search(ln):
        head, sep, ops = ln.partition("*/")
        ln = head + sep + VU_SPECIAL_OPERAND_RE.sub(r"$\1", ops)
    return ln


def fix_vu_text(text):
    """_fix_vu_operands on every instruction line of a listing."""
    return "\n".join(_fix_vu_operands(ln) if "*/" in ln and not ln.lstrip().startswith((".", "glabel", "jlabel", "dlabel")) else ln
                     for ln in text.split("\n"))


def fix_nonmatchings(root, asm_root="asm"):
    """splat writes the INCLUDE_ASM sources of C segments (asm/nonmatchings/) with rabbitizer's
    GNU mode off, so a VU0 macro instruction's accumulator operand reads `ACC`, which GNU as
    rejects ("invalid operands `vopmula.xyz ACC,$vf1,$vf2'"); the asm segments carry `$ACC`
    (round 23 WP2, 08-wp2-migrate-stretch-panic-usa.txt). Rewritten after every split;
    idempotent. Returns the number of files changed."""
    n = 0
    d = Path(root) / asm_root / "nonmatchings"
    for p in sorted(d.rglob("*.s")) if d.is_dir() else []:
        t = p.read_text(encoding="utf-8")
        new = fix_vu_text(t)
        if new != t:
            p.write_text(new, encoding="utf-8")
            n += 1
    return n


JTBL_ZERO_WORD_RE = re.compile(r"^(\s*/\* [0-9A-Fa-f]+ [0-9A-Fa-f]{8} 00000000 \*/\s+)\.word \.L0$")


def fix_jtbl_zero_words(root, asm_root="asm", siblings=()):
    """CodeWarrior pads a switch's jump table to 16 bytes with zero words, and spimdisasm 1.42.4 renders a zero entry of a
    jump table as the label of address 0, `.word .L0`, which no file defines (ld: undefined reference to `.L0'). The word
    is 0x00000000 in the image, so it is written as that word; the label was never a target (persona-4 run 2026-10-30-005
    F-3/F-5: 509 such words in the primary's data, 271 and 395 in two further releases). Every .s under the asm root but those in
    the folders of `siblings` (the other versions inside asm/, which may be splitting still and get a pass of their own), after
    every split; idempotent. Returns the number of lines changed."""
    n = 0
    d = Path(root) / asm_root
    for p in sorted(d.rglob("*.s")) if d.is_dir() else []:
        if p.relative_to(d).parts[0] in siblings:
            continue
        t = p.read_text(encoding="utf-8")
        if ".word .L0" not in t:
            continue
        out = []
        for ln in t.split("\n"):
            m = JTBL_ZERO_WORD_RE.match(ln)
            if m:
                ln = m.group(1) + ".word 0x00000000"
                n += 1
            out.append(ln)
        if "\n".join(out) != t:                 # a file left as it was keeps its time, by which a split that stands is known
            p.write_text("\n".join(out), encoding="utf-8")
    return n


# The whole environment CodeWarrior's compiler runs in, for every compile. Its register allocation can follow the layout of the
# process's start-up strings, and the environment is most of them: below about 2,500 bytes two units of one game compile to
# other registers than the original has, and at every size above that each unit gives the original's bytes. The third
# variable is there for its size alone.
MWCC_PAD = 6000
MWCC_ENV = {"PATH": "/usr/bin:/bin", "DPS2_PAD": " " * MWCC_PAD}


def mwcc_env_prefix():
    """MWCC_ENV in front of a command of a POSIX shell."""
    return f'env -i PATH={MWCC_ENV["PATH"]} DPS2_PAD="$(printf %{MWCC_PAD}s)"'


def mwccgap_command(*, python, mwccgap, wibo, mwcc, as_path, as_flags, cflags):
    """The ninja command (with $in and $out) that compiles a C file carrying INCLUDE_ASM:
    mwccgap's own options, the source and the object, then the compiler flags it passes on
    (mkst/mwccgap README: `mwccgap input.c output.o [ -O4,p ... ]`, "Any additional
    arguments will be passed through to the MWCC executable").

    mwccgap parses its own options with `~` as the prefix character after rewriting `--` to
    `~~`, and --as-flags takes `nargs="*"`: the assembler flags follow it as separate words
    and another `--` option must come next, or the list runs on into the positionals. One
    quoted `--as-flags='-EL -G0'` reaches the assembler as a single unknown option (round 23
    WP2, 07-wp2-unit-experiment.txt: "unrecognized option '-EL -no-pad-sections -G0'").

    The command closes its stdin: mwccgap reads the source from a stdin that is not a terminal,
    which hangs a compile on an open pipe or, fed data, takes $in for the output file."""
    q = shlex.quote
    extra = [f for f in shlex.split(as_flags) if not f.startswith(("-march=", "-mabi="))]
    return (f"{q(str(python))} {q(str(mwccgap))} --use-wibo --wibo-path={q(str(wibo))} --mwcc-path={q(str(mwcc))} "
            f"--as-path={q(str(as_path))} --as-march=r5900 --as-mabi=eabi --as-flags {' '.join(q(f) for f in extra)} "
            f"--macro-inc-path=include/macro.inc $in $out {cflags} -nostdinc -stderr -i include < /dev/null")


# ----------------------------------------------------------------------------- ee-gcc

EE_GCC_ENV = "env -i PATH=/usr/bin:/bin"


def is_ee_gcc(compiler_id):
    """Whether a compiler id names a build of ee-gcc (the other family is Metrowerks')."""
    return str(compiler_id or "").startswith("ee-gcc")


def ee_gcc_cpp_flags(flags):
    """What a C++ source adds to ee-gcc's flags: the language, since the driver knows no `.cp`, and no exception regions,
    unless the pinned flags ask for them. g++ 2.9x writes a .gcc_except_table entry for every function that has a local with a
    destructor; a game whose table covers the library's functions alone was built without them."""
    return ["-x", "c++"] + ([] if "-fexceptions" in shlex.split(flags or "") else ["-fno-exceptions"])


def ee_gcc_prefix(exe, flags, wibo=None):
    """The compile command up to the source. A Windows build (`.exe`) runs under wibo, a Linux build as it is; the environment
    is empty but for PATH, so that no GCC_EXEC_PREFIX or language setting of the caller reaches the compiler."""
    run = f"{shlex.quote(str(wibo))} " if str(exe).lower().endswith(".exe") else ""
    return f"{EE_GCC_ENV} {run}{shlex.quote(str(exe))} -c {flags} -nostdinc -I include"


def elf_sections(path):
    """{section name: (address, size)} of an executable's section headers, and its $gp from .reginfo (None without one)."""
    b = Path(path).read_bytes()
    shoff, = struct.unpack_from("<I", b, 32)
    shentsize, shnum, shstr = struct.unpack_from("<HHH", b, 46)
    out, gp = {}, None
    secs = [struct.unpack_from("<10I", b, shoff + i * shentsize) for i in range(shnum)] if shoff else []
    for s in secs:
        at = secs[shstr][4] + s[0]
        name = b[at:b.index(b"\0", at)].decode("ascii", "replace")
        if name and name not in out:
            out[name] = (s[3], s[5])
        if name == ".reginfo" and s[5] >= 24:
            gp, = struct.unpack_from("<I", b, s[4] + 20)
    return out, gp


class Original:
    """The original executable as the ee-gcc build reads it: words of the image, $gp, and the .lit4 pool."""

    def __init__(self, path):
        self.segs = load_segments(path)
        self.sections, self.gp = elf_sections(path)
        lo, size = self.sections.get(".lit4", (0, 0))
        self.lit4 = (lo, lo + size)
        self.names = {}             # address -> name, of the symbols the target names itself (pooled_literals)
        self.sized = []             # (address, size, name) of the ones with a size (own_constants)

    def read(self, addr, n):
        for v, d, _m in self.segs:
            if v <= addr and addr + n <= v + len(d):
                return d[addr - v:addr - v + n]
        return None

    def literal(self, word):
        """The .lit4 address an instruction word loads through $gp (`lwc1 $f, off($gp)`), or None."""
        if self.gp is None or word >> 26 != 0x31 or (word >> 21) & 31 != 28:
            return None
        a = self.gp + ((word & 0xFFFF) ^ 0x8000) - 0x8000
        return a if self.lit4[0] <= a < self.lit4[1] else None

    def literal_span(self, start, end):
        """(first, end) of the .lit4 entries the code in [start, end) loads, or None. ee-gcc's assembler gives every `li.s`
        an entry of its own, in instruction order, and merges none, so the entries of consecutive functions are consecutive
        (Snowboard Heaven: 1,031 loads, 1,031 entries, in one order). BuildError when they are not."""
        code = self.read(start, end - start) or b""
        got = [a for (w,) in struct.iter_unpack("<I", code[:len(code) // 4 * 4]) for a in [self.literal(w)] if a is not None]
        if not got:
            return None
        if any(b != a + 4 for a, b in zip(got, got[1:])):
            raise BuildError(f"the .lit4 entries of 0x{start:08X}-0x{end:08X} are not one run in instruction order: "
                             f"{', '.join(f'0x{a:08X}' for a in got[:6])}")
        return got[0], got[-1] + 4


EE_ASM_LINE = re.compile(r"^\s*/\* [0-9A-Fa-f]+ ([0-9A-Fa-f]{8}) ([0-9A-Fa-f]{8}) \*/\s+(\S+)[ \t]*(.*?)\s*$")
EE_OPERAND = re.compile(r"%(hi|lo|gp_rel)\(([^()]+)\)")
EE_SKIP = re.compile(r"^\s*(?:$|/\*.*\*/\s*$|#|\.set\b|\.section\b|\.include\b|\.type\b|\.size\b|\.align\b|nonmatching\b|endlabel\b|jlabel\b|glabel\b|\.L\w+:\s*$)")
EE_LABEL = re.compile(r"^\s*(?:alabel|ehlabel)\s+\"?([^\s\",]+)")


def ee_asm_statement(name, text, original):
    """splat's assembly of one function as a file-scope asm statement for ee-gcc's own assembler (GNU as 2.9), on one line.

    That assembler knows neither the register names nor `%gp_rel` of splat's listing, and some of the R5900's instructions by
    other names. So an instruction that carries no symbol goes in as its word, and one that does is written out with numbered
    registers: `%hi`/`%lo` as they are, a call by its name, a $gp-relative operand as the bare symbol declared small
    (`.extern sym, 4`), which the assembler itself turns into R_MIPS_GPREL16. A load from .lit4 is written `li.s $f, value`,
    the form the compiler gave the assembler: it puts the value in the unit's own .lit4, in instruction order, so the pool of a
    unit is whole whichever of its functions are still assembly. Branches stay inside the function and are words."""
    out, first, externs = [], None, []
    for ln in text.splitlines():
        m = EE_ASM_LINE.match(ln)
        if not m:
            lab = EE_LABEL.match(ln)
            if ln.split()[:2] == ["endlabel", name]:
                out.append(f".end {name}")     # here, so that the symbol's size leaves out the padding the split lists after it
            elif lab:
                out += [f".globl {lab.group(1)}", f"{lab.group(1)}:"]
            elif not EE_SKIP.match(ln):
                raise BuildError(f"{name}: a line ee-gcc's assembler is not given: {ln.strip()[:80]}")
            continue
        addr, word, op, rest = int(m.group(1), 16), int.from_bytes(bytes.fromhex(m.group(2)), "little"), m.group(3), m.group(4)
        first = addr if first is None else first
        rs, rt = (word >> 21) & 31, (word >> 16) & 31
        rel = EE_OPERAND.search(rest)
        lit = original.literal(word)
        if lit is not None:
            value, = struct.unpack("<f", original.read(lit, 4))
            out.append(f"li.s $f{rt},{value:.17g}")
        elif rel:
            kind, sym = rel.group(1), rel.group(2).replace(" ", "")
            reg = {"lwc1": "$f", "swc1": "$f", "lqc2": "$vf", "sqc2": "$vf"}.get(op, "$") + str(rt)
            if kind == "hi":
                out.append(f"lui {reg},%hi({sym})")
            elif kind == "lo":
                out.append(f"{op} {reg},%lo({sym})(${rs})" if "(" in rest[rel.end():] else f"{op} {reg},${rs},%lo({sym})")
            else:
                base = re.split(r"[+-]", sym, maxsplit=1)[0]
                if base not in externs:
                    externs.append(base)
                out.append(f"{'la' if op == 'addiu' else op} {reg},{sym}")
        elif op in ("jal", "j") and not rest.startswith((".L", "0x")):
            out.append(f"{op} {rest}")
        elif op == ".word" and re.match(r"[A-Za-z_]", rest):
            out.append(f".word {rest}")
        else:
            out.append(f".word 0x{word:08X}")
    if first is None:
        raise BuildError(f"{name}: no instruction in its assembly")
    lines = [".section .text", f".align {3 if first % 8 == 0 else 2}", f".globl {name}", f".ent {name}", f"{name}:", ".set noreorder", ".set noat",
             *out, *([] if f".end {name}" in out else [f".end {name}"]), ".set at", ".set reorder", *(f".extern {s}, 4" for s in externs), ".previous"]
    return '__asm__("' + "\\n".join(x.replace("\\", "\\\\").replace('"', '\\"') for x in lines) + '");'


def ee_unit_source(root, text, original):
    """A C or C++ unit with every INCLUDE_ASM line replaced by its function's asm statement (ee_asm_statement); the line numbers stay."""
    root = Path(root)

    def one(m):
        p = root / m.group(1) / f"{m.group(2)}.s"
        if not p.is_file():
            raise BuildError(f"{p.relative_to(root)} is not on disk: split the executable first")
        return ee_asm_statement(m.group(2), p.read_text(encoding="utf-8", errors="replace"), original)
    if re.search(r"^\s*INCLUDE_RODATA\s*\(", text, re.M):
        raise BuildError("INCLUDE_RODATA is not built for ee-gcc: a function's constants stay in the data assembly")
    return re.sub(r'^[ \t]*INCLUDE_ASM\s*\(\s*"([^"]+)"\s*,\s*([A-Za-z_]\w*)\s*\)\s*;?[ \t]*$', one, text, flags=re.M)


class Obj:
    """A relocatable ELF32 little-endian object, read for its functions, their relocations and its data."""

    def __init__(self, data):
        self.b = bytes(data)
        b = self.b
        self.shoff, = struct.unpack_from("<I", b, 32)
        shentsize, shnum, shstr = struct.unpack_from("<HHH", b, 46)
        self.secs = [list(struct.unpack_from("<10I", b, self.shoff + i * shentsize)) for i in range(shnum)]
        self.names = [self._str(self.secs[shstr][4] + s[0]) for s in self.secs]
        self.gp0, self.syms, self.symtab = 0, [], None
        for i, s in enumerate(self.secs):
            if self.names[i] == ".reginfo" and s[5] >= 24:
                self.gp0, = struct.unpack_from("<i", b, s[4] + 20)
            if s[1] == 2:
                self.symtab = i
                stro = self.secs[s[6]][4]
                for off in range(s[4], s[4] + s[5], 16):
                    st_name, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", b, off)
                    self.syms.append({"name": self._str(stro + st_name), "value": value, "size": size, "type": info & 15,
                                      "bind": info >> 4, "sec": shndx if 0 < shndx < shnum else None})

    def _str(self, at):
        return self.b[at:self.b.index(b"\0", at)].decode("utf-8", "replace")

    def function(self, name):
        return next((s for s in self.syms if s["name"] == name and s["type"] == 2 and s["sec"] is not None), None)

    def relocs(self, sec):
        """[(file offset of the entry, offset in the section, type, symbol index)] of a section, in entry order."""
        out = []
        for s in self.secs:
            if s[1] == 9 and s[7] == sec:
                for at in range(s[4], s[4] + s[5], 8):
                    off, info = struct.unpack_from("<II", self.b, at)
                    out.append((at, off, info & 255, info >> 8))
        return out

    def word(self, sec, off):
        return struct.unpack_from("<I", self.b, self.secs[sec][4] + off)[0]

    def targets(self, sec):
        """[(entry offset, offset, type, symbol index, addend)]: an entry's symbol and the addend its instruction (or word) holds,
        the two halves of an address joined. A $gp-relative field counts from the object's own $gp value when the symbol is local."""
        rows, hi = self.relocs(sec), {}
        for k, (_at, off, typ, sym) in enumerate(rows):
            if typ == 6:
                hi.setdefault(sym, []).append(k)
        out = [None] * len(rows)
        for k, (at, off, typ, sym) in enumerate(rows):
            w = self.word(sec, off)
            lo = ((w & 0xFFFF) ^ 0x8000) - 0x8000
            add = 0
            if typ == 5:
                nxt = next((r for r in rows[k + 1:] if r[2] == 6 and r[3] == sym), None)
                low = self.word(sec, nxt[1]) & 0xFFFF if nxt else 0
                add = ((w & 0xFFFF) << 16) + ((low ^ 0x8000) - 0x8000)
            elif typ == 6:
                prev = next((r for r in reversed(rows[:k]) if r[2] == 5 and r[3] == sym), None)
                add = (((self.word(sec, prev[1]) & 0xFFFF) << 16) if prev else 0) + lo
            elif typ in (7, 8):
                add = lo + (self.gp0 if self.syms[sym]["bind"] == 0 else 0)
            elif typ == 4:
                add = (w & 0x3FFFFFF) << 2
            elif typ == 2:
                add = w
            out[k] = (at, off, typ, sym, add & 0xFFFFFFFF if typ in (2, 5, 6) else add)
        return out


def settle_symbols(data):
    """An object of ee-gcc's assembler with its symbol table in the order the ELF format asks for: that assembler counts its section
    symbols alone in sh_info and puts further local ones (`gcc2_compiled.`) behind them, and today's ld refuses the object
    ("local symbol at index 6 (>= sh_info of 6)"). The local symbols go first, sh_info counts them, the relocations follow.
    A load from .lit4 is written as the $gp-relative load it is (R_MIPS_LITERAL as R_MIPS_GPREL16): that ld reads the first kind's
    offset from the object's $gp, -0x4000, as 0xC000 and calls it out of range."""
    o = Obj(data)
    b = bytearray(o.b)
    at, size = o.secs[o.symtab][4], o.secs[o.symtab][5]
    order = sorted(range(len(o.syms)), key=lambda i: o.syms[i]["bind"] != 0)
    b[at:at + size] = b"".join(o.b[at + 16 * i:at + 16 * i + 16] for i in order)
    struct.pack_into("<I", b, o.shoff + 40 * o.symtab + 28, sum(1 for s in o.syms if s["bind"] == 0))
    new = {old: i for i, old in enumerate(order)}
    for sec in range(len(o.secs)):
        for entry, _off, typ, sym in o.relocs(sec):
            struct.pack_into("<I", b, entry + 4, new[sym] << 8 | (7 if typ == 8 else typ))
    return bytes(b)


ADDRESS_NAME = re.compile(r"^(?:D|func|jtbl|ehtbl|\.L|L)_?([0-9A-Fa-f]{8})$")


def name_local_data(obj, target, name, read, addr_of=None):
    """(the compiled object's bytes with function `name`'s references to its own literals, strings and tables written as the
    target writes them, {placed: {section: address}, spans: {section: (address, end)}, unresolved: [text]}).

    ee-gcc refers to what a function brings along (a float in .lit4, a string or a jump table in .rodata) by section and offset;
    the split names the same bytes by address. The two are one reference only when the bytes are the same: each such relocation
    is compared with the original image at the address the target's relocation at that place names, over the length of the item,
    and takes the target's symbol, type and field when they are equal. One that is not equal, or has no counterpart, stays as it
    is and is listed: the function is then not a match, whatever its instructions say. `read(addr, n)` gives the image's bytes,
    `addr_of(symbol)` an address for a symbol whose name does not carry one. `placed` is where a section of the object lies as a
    whole, absent when its items lie at several distances (a string an earlier function of the original's file already held);
    `spans` is the range its items take in the image."""
    o, t = Obj(obj), Obj(target)
    fo, ft = o.function(name), t.function(name)
    facts = {"placed": {}, "spans": {}, "unresolved": []}
    if fo is None or ft is None:
        return o.b, facts

    def address(sym):
        m = ADDRESS_NAME.match(sym)
        return (addr_of(sym) if addr_of else None) or (int(m.group(1), 16) if m else None)

    refs = {}                                   # section -> the offsets anything in the object refers to: where its items begin
    for i, s in enumerate(o.secs):
        for _at, _off, _typ, sym, add in (o.targets(i) if s[1] == 1 else []):
            y = o.syms[sym]
            if y["sec"] is not None:
                refs.setdefault(y["sec"], set()).add(y["value"] + add if y["type"] == 3 or y["bind"] == 0 else y["value"])
    in_fn = lambda f, off: f["value"] <= off < f["value"] + f["size"]           # noqa: E731
    theirs = {}                                 # offset -> (type, symbol, addend, whether the target object holds the data itself)
    for _at, off, typ, sym, add in t.targets(ft["sec"]):
        if in_fn(ft, off):
            y, held = t.syms[sym], t.syms[sym]["sec"] is not None and t.syms[sym]["sec"] != ft["sec"]
            if held and y["type"] == 3:         # a table cut into the target's own .rodata is referred to by section there too
                y = next((s for s in t.syms if s["sec"] == y["sec"] and s["type"] != 3 and s["value"] == add), y)
                add -= y["value"]
            theirs[off - ft["value"]] = (typ, y["name"], add, held)
    b, added, places = bytearray(o.b), {}, {}

    def same(sec, off, addr):
        """The length of the item at `off` of a section when it holds what the image holds at addr, else None; a word that points
        into the object's code (a jump table's) is compared as the address it will have."""
        nm = o.names[sec]
        size = o.secs[sec][5]
        end = off + 4 if nm == ".lit4" else min([r for r in refs.get(sec, ()) if r > off] + [size])
        if o.secs[sec][1] == 8:
            return end - off                     # .sbss, .bss: nothing to compare but the place
        mine = bytearray(o.b[o.secs[sec][4] + off:o.secs[sec][4] + end])
        for _at, roff, typ, sym, add in o.targets(sec):
            if off <= roff < end and typ == 2:
                y = o.syms[sym]
                base = address(y["name"]) if y["type"] != 3 else None
                if y["sec"] is not None and o.names[y["sec"]] == ".text":
                    f = next((f for f in o.syms if f["type"] == 2 and f["sec"] == y["sec"] and in_fn(f, y["value"] + add)), None)
                    fa = address(f["name"]) if f else None
                    base = None if fa is None else fa + y["value"] - f["value"]
                if base is None:
                    return None
                struct.pack_into("<I", mine, roff - off, (base + add) & 0xFFFFFFFF)
        img = read(addr, len(mine))
        if img is None:
            return None
        n = len(bytes(mine).rstrip(b"\0"))        # the padding behind the item is the next item's alignment, not its bytes
        return len(mine) if bytes(mine) == img else max(n, 1) if len(mine) - n < 8 and mine[:n] == img[:n] and (
            n == len(mine) or img[n] == 0) else None

    for at, off, typ, sym, add in o.targets(fo["sec"]):
        y = o.syms[sym]
        if not in_fn(fo, off) or y["sec"] is None or (y["bind"] != 0 and y["type"] != 3):
            continue
        k = off - fo["value"]
        where = y["value"] + add
        if y["sec"] == fo["sec"]:
            f = next((f for f in o.syms if f["type"] == 2 and f["sec"] == y["sec"] and f["value"] == where), None)
            if f is None:
                facts["unresolved"].append(f"+0x{k:X}: a code address inside the object")
                continue
            new, field = (f["name"], None), 0
        else:
            hit = theirs.get(k)
            addr = address(hit[1]) if hit else None
            size = same(y["sec"], where, addr + hit[2]) if addr is not None and (hit[0] == typ or {hit[0], typ} <= {7, 8}) else None
            if size is None:
                facts["unresolved"].append(f"+0x{k:X}: {o.names[y['sec']]}+0x{where:X} is not what the target reads"
                                           + (f" at {hit[1]}" if hit else " there"))
                continue
            sec, a = o.names[y["sec"]], addr + hit[2]
            places.setdefault(sec, set()).add(a - where)
            lo, hi = facts["spans"].get(sec, (a, a + size))
            facts["spans"][sec] = (min(lo, a), max(hi, a + size))
            # data the target object holds stays data of this object, under the target's name for it
            new = (hit[1], (y["sec"], where - hit[2]) if hit[3] else None)
            field = struct.unpack_from("<I", t.b, t.secs[ft["sec"]][4] + ft["value"] + k)[0] & 0xFFFF
        idx = added.setdefault(new, len(o.syms) + len(added))
        struct.pack_into("<I", b, at + 4, idx << 8 | (7 if typ == 8 else typ))
        pos = o.secs[fo["sec"]][4] + off
        w, = struct.unpack_from("<I", b, pos)
        struct.pack_into("<I", b, pos, (w & 0xFC000000) if typ == 4 else (w & 0xFFFF0000) | field)
    facts["placed"] = {sec: next(iter(v)) for sec, v in places.items() if len(v) == 1}
    if added:
        # the symbols go behind the table's last (they are global), the grown table and its strings to the end of the file
        sy = o.secs[o.symtab]
        st = o.secs[sy[6]]
        strs, syms = bytearray(o.b[st[4]:st[4] + st[5]]), bytearray(o.b[sy[4]:sy[4] + sy[5]])
        for nm, at in added:
            syms += struct.pack("<IIIBBH", len(strs), at[1] if at else 0, 0, 1 << 4 | (1 if at else 0), 0, at[0] if at else 0)
            strs += nm.encode() + b"\0"
        for i, blob in ((o.symtab, syms), (sy[6], strs)):
            b += b"\0" * (-len(b) % 4)
            struct.pack_into("<II", b, o.shoff + 40 * i + 16, len(b), len(blob))
            b += blob
    return bytes(b), facts


POOLS = (".lit4", ".lit8", ".sdata")        # where CodeWarrior's builds put a constant that they load through $gp


def pooled_literals(data, original, addr_of=None):
    """(a CodeWarrior object whose literals are the original image's, [text of each one that is not]).

    CodeWarrior writes a constant it loads through $gp (`lwc1 $f, %gp_rel(@12)($gp)`) into the object's own .lit4, .lit8 or .sdata,
    and its linker kept one copy of each value for the whole program: the copy lies in the original's small data, which the split
    holds under a name by address. So the load of a function `name` is read in the original too: when it is the same instruction, and the image
    holds the literal's bytes where it points, the load takes a weak absolute symbol of that address, under the split's name.
    An object whose every use of such a section is such a load brings none of its own to the link; any other object is left as it is.
    `addr_of(symbol)` gives the address of a symbol whose name does not carry one, or carries another release's."""
    o = Obj(data)
    small = {i for i, n in enumerate(o.names) if n in POOLS and o.secs[i][5]}
    if not small or original.gp is None:
        return o.b, []

    def address(name):
        m = ADDRESS_NAME.match(name)
        return (addr_of(name) if addr_of else None) or (int(m.group(1), 16) if m else None)

    # a named object there (a small variable the file defines) is not a literal: such a file is not touched
    if any(y["sec"] in small and y["type"] != 3 and not re.fullmatch(r"@\d+", y["name"]) for y in o.syms):
        return o.b, []
    moves, wrong = [], []
    for i, s in enumerate(o.secs):
        for at, off, typ, sym, add in (o.targets(i) if s[1] == 1 else []):
            y = o.syms[sym]
            if y["sec"] not in small:
                continue
            f = next((f for f in o.syms if f["type"] == 2 and f["sec"] == i and f["value"] <= off < f["value"] + f["size"]), None)
            start = address(f["name"]) if f else None
            where, size = y["value"] + add, y["size"] if y["type"] != 3 and not add else 4
            mine = o.b[o.secs[y["sec"]][4] + where:o.secs[y["sec"]][4] + where + size]
            here = original.read(start + off - f["value"], 4) if start else None
            word, theirs = o.word(i, off), struct.unpack("<I", here)[0] if here else None
            to = original.gp + ((theirs & 0xFFFF) ^ 0x8000) - 0x8000 if theirs is not None else None
            if typ not in (7, 8) or theirs is None or (word ^ theirs) >> 16 or original.read(to, len(mine)) != mine:
                wrong.append(f"{f['name'] if f else o.names[i]}+0x{off - (f['value'] if f else 0):X}: the literal {mine.hex()} is not what the "
                             "original loads there")
                continue
            moves.append((at, i, off, to))
    if wrong or not moves:
        return o.b, wrong
    b = bytearray(o.b)
    named = {}
    for name in [y["name"] for y in o.syms if y["bind"] != 0 and y["sec"] is None and y["name"]]:
        named.setdefault(address(name), name)                  # a name the object itself uses for the address
    tab, strs = o.secs[o.symtab], o.secs[o.secs[o.symtab][6]]
    syms, names, new = bytearray(o.b[tab[4]:tab[4] + tab[5]]), bytearray(o.b[strs[4]:strs[4] + strs[5]]), {}
    for at, sec, off, to in moves:
        if to not in new:
            label = (original.names.get(to) if original.names else None) or named.get(to) or f"D_{to:08X}"
            new[to] = len(syms) // 16
            syms += struct.pack("<IIIBBH", len(names), to, 0, 2 << 4, 0, 0xFFF1)
            names += label.encode() + b"\0"
        struct.pack_into("<I", b, at + 4, new[to] << 8 | 7)
        struct.pack_into("<H", b, o.secs[sec][4] + off, 0)
    for i, y in enumerate(o.syms):
        if y["sec"] in small:
            struct.pack_into("<II", syms, 16 * i + 4, 0, 0)     # the emptied section's own symbols
    for idx, body in ((o.symtab, syms), (tab[6], names)):
        b += b"\0" * (-len(b) % 16)
        struct.pack_into("<I", b, o.shoff + 40 * idx + 16, len(b))
        struct.pack_into("<I", b, o.shoff + 40 * idx + 20, len(body))
        b += body
    for i in small:
        struct.pack_into("<I", b, o.shoff + 40 * i + 20, 0)
    return bytes(b), []


OWN_SECTIONS = (".data", ".rodata")        # where CodeWarrior's builds put a string literal and a local array's initialiser


def own_constants(data, original, addr_of=None):
    """(a CodeWarrior object whose string literals and local initialisers are the original image's, [text of each one that is not]).

    CodeWarrior writes each constant a function brings along (`"%f"`, the values of `f32 up[3] = {0.0f, 1.0f, 0.0f};`) as an item `@<n>` in a
    section of its own, and the code takes its address with a `%hi`/`%lo` pair. The original's code at that place holds the address the
    constant got in the game, and the split's data holds the bytes. So each such pair is read in the original too: when the instructions are
    the same, every pair of an item gives one address, and the image holds the item's bytes there, the pairs take a weak absolute symbol of
    that address, under the split's name, and the item leaves the object. A pointer inside an item is compared as the address it will
    have. A jump table (its words point into the function) keeps its place in the object, as does any item that one of these tests fails:
    the caller then sees the section in the object. An item gets a text when the code is the original's and the bytes are not."""
    o = Obj(data)
    held = {}                                                    # section -> the item it holds
    for i, n in enumerate(o.names):
        own = [y for y in o.syms if y["sec"] == i and y["type"] != 3]
        if n in OWN_SECTIONS and o.secs[i][1] == 1 and o.secs[i][5] and len(own) == 1 and own[0]["value"] == 0 and own[0]["bind"] == 0 \
                and re.fullmatch(r"@\d+", own[0]["name"]):
            held[i] = own[0]
    if not held:
        return o.b, []

    def address(name):
        m = ADDRESS_NAME.match(name)
        return (addr_of(name) if addr_of else None) or (int(m.group(1), 16) if m else None)

    uses, at_code, bad = {i: set() for i in held}, [], set()     # section -> the addresses its uses in the original give it
    for i, s in enumerate(o.secs):
        rows = o.targets(i) if s[1] == 1 and o.names[i] == ".text" else []
        if not any(o.syms[r[3]]["sec"] in held for r in rows):
            continue
        for k, (at, off, typ, sym, add) in enumerate(rows):
            y = o.syms[sym]
            if y["sec"] not in held:
                continue
            f = next((f for f in o.syms if f["type"] == 2 and f["sec"] == i and f["value"] <= off < f["value"] + f["size"]), None)
            start = address(f["name"]) if f else None
            pair = next((r for r in (rows[k + 1:] if typ == 5 else reversed(rows[:k])) if r[2] == 11 - typ and r[3] == sym), None)
            words = [original.read(start + p - f["value"], 4) if start is not None else None for p in ((off, pair[1]) if pair else (off,))]
            if typ not in (5, 6) or pair is None or None in words:
                bad.add(y["sec"])
                continue
            here, there = (struct.unpack("<I", w)[0] for w in words)
            hi, lo = (here, there) if typ == 5 else (there, here)
            if (o.word(i, off) ^ here) >> 16 or (o.word(i, pair[1]) ^ there) >> 16:
                bad.add(y["sec"])
                continue
            to = ((hi & 0xFFFF) << 16) + ((lo & 0xFFFF) ^ 0x8000) - 0x8000
            uses[y["sec"]].add(to - y["value"] - add)
            at_code.append((y["sec"], at, i, off, typ, to))
    inner = {i: [(off, typ, sym, add) for _at, off, typ, sym, add in o.targets(i)] for i in held}
    todo = list(held)
    while todo:                                                  # an item only another item points to (a string of a list) lies where the image's word says
        i = todo.pop()
        if i in bad or len(uses[i]) != 1:
            continue
        for off, typ, sym, add in inner[i]:
            j, word = o.syms[sym]["sec"], original.read(next(iter(uses[i])) + off, 4)
            if j in held and typ == 2 and word is not None and struct.unpack("<I", word)[0] - add not in uses[j]:
                uses[j].add(struct.unpack("<I", word)[0] - add)
                todo.append(j)
    moved, wrong = {}, []
    for i in held:
        mine = bytearray(o.b[o.secs[i][4]:o.secs[i][4] + o.secs[i][5]])
        for off, typ, sym, add in inner[i]:
            y = o.syms[sym]
            to = next(iter(uses[y["sec"]])) if y["sec"] in held and len(uses[y["sec"]]) == 1 else address(y["name"]) if y["sec"] is None else None
            if typ != 2 or to is None:
                bad.add(i)
            else:
                struct.pack_into("<I", mine, off, (to + add) & 0xFFFFFFFF)
        if i in bad or len(uses[i]) != 1:
            continue
        a = next(iter(uses[i]))
        image = original.read(a, len(mine)) or b""
        if image == bytes(mine):
            moved[i] = a
        else:
            k = next((k for k in range(0, len(mine), 4) if image[k:k + 4] != mine[k:k + 4]), 0)
            wrong.append(f"the constant {held[i]['name']} ({len(mine)} bytes) stands at 0x{a:08X} in the original, which holds {image[k:k + 4].hex(' ')} at "
                         f"+0x{k:X} where this one has {mine[k:k + 4].hex(' ')}")
    # a list and the texts it points to leave the object together or not at all
    links = [(i, o.syms[sym]["sec"]) for i in held for _off, _typ, sym, _add in inner[i] if o.syms[sym]["sec"] in held]
    while any((i in moved) != (j in moved) for i, j in links):
        for i, j in links:
            if (i in moved) != (j in moved):
                moved.pop(i, None)
                moved.pop(j, None)
    if not moved:
        return o.b, wrong
    b, taken = bytearray(o.b), {}
    for k, y in enumerate(o.syms):
        if y["bind"] != 0 and y["sec"] is None and y["name"]:
            taken.setdefault(y["name"], k)
    tab, strs = o.secs[o.symtab], o.secs[o.secs[o.symtab][6]]
    syms, names = bytearray(o.b[tab[4]:tab[4] + tab[5]]), bytearray(o.b[strs[4]:strs[4] + strs[5]])
    for sec, at, i, off, typ, to in at_code:
        if sec not in moved:
            continue
        label, base = next(((n, a) for a, size, n in original.sized if a <= to < a + size), (None, to))
        label = label or original.names.get(to) or f"D_{to:08X}"
        if label not in taken:
            taken[label] = len(syms) // 16
            syms += struct.pack("<IIIBBH", len(names), base, 0, 2 << 4, 0, 0xFFF1)
            names += label.encode() + b"\0"
        struct.pack_into("<I", b, at + 4, taken[label] << 8 | typ)
        struct.pack_into("<H", b, o.secs[i][4] + off, (to - base + 0x8000 >> 16 if typ == 5 else to - base) & 0xFFFF)
    for i, y in enumerate(o.syms):
        if y["sec"] in moved:
            struct.pack_into("<II", syms, 16 * i + 4, 0, 0)     # the emptied section's own symbols
    for idx, body in ((o.symtab, syms), (tab[6], names)):
        b += b"\0" * (-len(b) % 16)
        struct.pack_into("<II", b, o.shoff + 40 * idx + 16, len(b), len(body))
        b += body
    for i, s in enumerate(o.secs):
        if i in moved or s[1] == 9 and s[7] in moved:
            struct.pack_into("<I", b, o.shoff + 40 * i + 20, 0)
    return bytes(b), wrong


def symbol_addresses(text):
    """{name: address} of a splat symbol_addrs.txt."""
    return {m.group(1): int(m.group(2), 16) for m in re.finditer(r"^\s*([\w.$]+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", text, re.M)}


def symbol_sizes(text):
    """[(address, size, name)] of the data symbols of a splat symbol_addrs.txt that carry a size: the split writes a place inside one as
    `name + 0x<offset>`."""
    return [(int(a, 16), int(size, 0), n) for n, a, rest in re.findall(r"^\s*([\w.$]+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;(.*)$", text, re.M)
            if "type:func" not in rest for size in re.findall(r"\bsize:(\w+)", rest)[:1]]


def name_literals(path, original, symbols=None):
    """An object file of CodeWarrior with its constants named as the split names them (pooled_literals, own_constants), rewritten only
    when it has some; `original` is an Original or a path, `symbols` {name: address} or a symbol_addrs.txt. [text of each constant that is
    not the original's]."""
    data = Path(path).read_bytes()
    if not any(p.encode() + b"\0" in data for p in POOLS + OWN_SECTIONS):
        return []
    if not isinstance(original, Original):
        original = Original(original)
    if symbols is not None and not isinstance(symbols, dict):
        text = Path(symbols).read_text(encoding="utf-8") if Path(symbols).is_file() else ""
        symbols, original.sized = symbol_addresses(text), symbol_sizes(text)
    original.names = {a: n for n, a in (symbols or {}).items()}
    new, wrong = pooled_literals(data, original, (symbols or {}).get)
    new, other = own_constants(new, original, (symbols or {}).get)
    if new != data:
        Path(path).write_bytes(new)
    return wrong + other


def report_object(built, expected, original, symbols=None):
    """A built unit as the report compares it: every function's references to its own data named as the split names them
    (name_local_data)."""
    data, exp = Path(built).read_bytes(), Path(expected).read_bytes()
    addrs = symbol_addresses(Path(symbols).read_text(encoding="utf-8")) if symbols and Path(symbols).is_file() else {}
    for f in [s["name"] for s in Obj(exp).syms if s["type"] == 2 and s["sec"] is not None]:
        data, _facts = name_local_data(data, exp, f, original.read, addrs.get)
    return data


VERSION_IF = re.compile(r"^\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)$")
VERSION_COND = re.compile(r"^(?:defined\s*\(?\s*VERSION_([A-Z0-9_]+)\s*\)?|VERSION_([A-Z0-9_]+))$")


def _version_truth(kind, cond, vid):
    """True/False for a condition on VERSION_<ID> macros alone (`#ifdef VERSION_EU`, `#if VERSION_EU || VERSION_JP`,
    `#if !defined(VERSION_US)`), None for any other condition (left to the compiler)."""
    want = vid.upper()
    # a trailing comment is not part of the condition (`#if VERSION_EU /* Freak Out */`; remediation 2026-10-17-remediation-34,
    # ps2-pack-8: it was left to a compiler that has no VERSION_ macro defined)
    cond = re.sub(r"/\*.*?\*/", " ", re.sub(r"//.*$", "", cond)).strip()
    if kind in ("ifdef", "ifndef"):
        m = re.fullmatch(r"\s*VERSION_([A-Z0-9_]+)\s*", cond)
        if not m:
            return None
        hit = m.group(1) == want
        return hit if kind == "ifdef" else not hit
    terms = [x.strip() for x in re.split(r"\|\|", cond.strip())]
    vals = []
    for term in terms:
        neg = term.startswith("!")
        term = term.lstrip("!").strip().strip("()").strip()
        m = VERSION_COND.fullmatch(term)
        if not m:
            return None
        hit = (m.group(1) or m.group(2)) == want
        vals.append(not hit if neg else hit)
    return any(vals)


def version_source(text, vid, asm_root="asm"):
    """A C file as version `vid` sees it: a conditional on VERSION_<ID> macros resolved (the lines of the other branches
    blanked, so line numbers stay), any other preprocessor line kept for the compiler, and the INCLUDE_ASM / INCLUDE_RODATA
    paths under asm/ pointed at `asm_root` (asm/<id> for a sibling)."""
    out, stack = [], []          # stack of [handled: None|bool(any branch taken), active: bool, ours: bool]
    for ln in text.split("\n"):
        m = VERSION_IF.match(ln)
        live = all(f[1] for f in stack)
        if m:
            kind, cond = m.group(1), m.group(2)
            if kind in ("if", "ifdef", "ifndef"):
                truth = _version_truth(kind, cond, vid)
                if truth is None and "VERSION_" in cond:
                    # the compiler defines no VERSION_ macro, so it would take the wrong branch in silence (remediation-34)
                    raise BuildError(f"#{kind} {cond.strip()} mixes a VERSION_ condition with another: write the VERSION_ test as its own #if")
                if truth is None:
                    stack.append([None, True, False])
                    out.append(ln)
                else:
                    stack.append([truth, truth, True])
                    out.append("")
                continue
            if not stack:
                out.append(ln)
                continue
            top = stack[-1]
            if not top[2]:
                if kind == "endif":
                    stack.pop()
                out.append(ln)
                continue
            if kind == "elif":
                truth = _version_truth("if", cond, vid)
                if truth is None:
                    raise BuildError(f"#elif {cond.strip()} mixes a VERSION_ condition with another: write it as its own #if")
                top[1] = (not top[0]) and truth
                top[0] = top[0] or truth
            elif kind == "else":
                top[1] = not top[0]
                top[0] = True
            elif kind == "endif":
                stack.pop()
            out.append("")
            continue
        if not live:
            out.append("")
            continue
        if asm_root != "asm" and ("INCLUDE_ASM" in ln or "INCLUDE_RODATA" in ln):
            ln = re.sub(r'(INCLUDE_(?:ASM|RODATA)\(\s*")asm/', lambda mm: mm.group(1) + asm_root + "/", ln)
        out.append(ln)
    if stack:
        raise BuildError("an #if on a VERSION_ macro is not closed")
    return "\n".join(out)


def ninja_text(root, basename, objs, *, as_path, as_flags, ld_path, cc_prefix, env_prefix="", ld_scripts=(),
               header="", mwccgap=None, check=None, expected=None, build_root="build", version=None, vsrc_cmd=None, rules=True,
               asm_root=None, primary_version=None, cpp_flags=None, unit_cmd=None, report_cmd=None, elf=None, obj_cmd=None, lit_cmd=None,
               symbols=None):
    """build.ninja for one executable (`primary_version`: the primary's release id, for its own VERSION_ conditionals).

    as_path/ld_path    the MIPS assembler and linker; env_prefix goes before both
                       (LD_LIBRARY_PATH for the Debian binutils' libbfd)
    cc_prefix          the compile command up to the source: `<wibo> <mwccps2.exe> -c <flags>
                       -nostdinc -stderr -i include`; empty when no compiler is pinned. CodeWarrior's
                       rules start it, and mwccgap, under MWCC_ENV whatever the caller's environment is
    ld_scripts         extra -T files (undefined_syms.txt and splat's two auto lists)
    mwccgap            the command (with $in and $out in place) that compiles a C file
                       carrying INCLUDE_ASM, or None (such a file is then a build error, named)
    check              {"cmd": ..., "out": ...}: a check edge after the link, made the default
    expected           [(object, asm source)] assembled for objdiff only, never linked

    build_root         build/ for the primary, build/<id> for a sibling version
    version, vsrc_cmd  a sibling version: every C file is first written as that version sees it
                       (`vsrc_cmd` with $in, $out, $version and $asmroot: tools/dps2build.py vsrc)
                       under <build_root>/vsrc/, and compiled from there
    asm_root           the sibling's asm folder (asm/<id>)
    rules              False when another version's text already defined the rules (one
                       build.ninja holding several versions)
    cpp_flags          what a C++ source adds before its name (CPP_FLAGS, CodeWarrior's, by default)
    unit_cmd           ee-gcc only, in mwccgap's place: the command (with $in and $out) that writes a
                       C file carrying INCLUDE_ASM with its assembly inside (`eeunit`)
    obj_cmd            ee-gcc only: the command (its input and output follow) that writes a compiled object
                       as today's ld reads it (`eeobj`); ee-gcc writes one .text, so nothing is merged
    lit_cmd            CodeWarrior only: the command (its object follows; with $original and $symbols) that names a compiled
                       object's pooled constants as the split names them (`mwlit`), in place
    elf                this version's original executable, which `eeunit`, `eereport` and `mwlit` read
    symbols            this version's symbol_addrs.txt, which `mwlit` reads
    report_cmd         ee-gcc only: the command (with $in and $out) that writes a built unit as the
                       report compares it (`eereport`), one edge per `expected` object

    Every object of CodeWarrior is merged with `ld -r` before the link: mwccps2 emits one .text
    section per function, each with sh_addralign 16, and the linker script's SUBALIGN(4)
    (patch_subalign) would pack a multi-function object's sections 4-aligned. `ld -r`
    honours each section's alignment and fills with zeros, so a translation unit enters the
    link as one .text laid out as the compiler meant it (round 23 WP2,
    07-wp2-unit-experiment.txt: a five-function unit 32 bytes short before, byte-identical
    after). A one-function object is unchanged by it.
    """
    root = Path(root)
    no_cc = "echo 'no compiler pinned (run calibrate)'; false"
    merge = f" && {obj_cmd} $out.sections.o $out" if obj_cmd else f" && {env_prefix}{shlex.quote(str(ld_path))} -EL -r -o $out $out.sections.o"
    if lit_cmd and not obj_cmd:
        merge = f" && {lit_cmd} $out.sections.o" + merge
    ldtag = f"ld_{version}" if version else "ld"
    cpp = CPP_FLAGS if cpp_flags is None else cpp_flags
    env = "" if obj_cmd else "$mwccenv "          # ee-gcc's prefix brings its own (ee_gcc_prefix)
    lines = [header or f"# build.ninja for {basename}; do not edit, re-run configure.py"] if rules else [f"# {basename} ({version or 'primary'})"]
    if not rules:
        lines += _version_edges(root, basename, objs, build_root=build_root, version=version, vsrc_cmd=vsrc_cmd, mwccgap=mwccgap or unit_cmd,
                                ld_scripts=ld_scripts, check=check, expected=expected, env_prefix=env_prefix, ld_path=ld_path, ldtag=ldtag,
                                asm_root=asm_root, primary_version=primary_version, elf=elf, report_cmd=report_cmd, symbols=symbols)
        return "\n".join(lines) + "\n"
    lines += [f"asflags = {as_flags}",
             *([] if obj_cmd else ["mwccenv = " + mwcc_env_prefix().replace("$", "$$")]),
             "rule as",
             f"  command = {env_prefix}{shlex.quote(str(as_path))} $asflags -I include -o $out $in",
             "  description = as $in",
             "rule cc",
             f"  command = {env}{cc_prefix} $in -o $out.sections.o{merge}" if cc_prefix else f"  command = {no_cc}",
             "  description = cc $in",
             # C++ (a .cp source): the same pinned build and flags plus -Cpp_exceptions off, which
             # removes the .exceptix section the original image has no room for and leaves .text
             # byte-identical (K1 §12)
             "rule ccp",
             f"  command = {env}{cc_prefix} " + " ".join(cpp) + f" $in -o $out.sections.o{merge}" if cc_prefix else f"  command = {no_cc}",
             "  description = c++ $in"]
    if unit_cmd:
        for rule, extra, ext, what in (("ccgap", "", ".c", "cc"), ("ccgapp", " " + " ".join(cpp), ".cp", "c++")):
            unit = f"$out.unit{ext}"
            lines += [f"rule {rule}", f"  command = {unit_cmd.replace('$out', unit)} && {cc_prefix}{extra} {unit} -o $out.sections.o{merge}",
                      f"  description = {what} (INCLUDE_ASM) $in"]
    if mwccgap:
        # the template carries $in and $out where mwccgap wants them: its own options,
        # then the source and the object, then the flags it passes to the compiler
        gap_cmd = mwccgap.replace(" $out ", " $out.sections.o ", 1)
        lines += ["rule ccgap", f"  command = {env}{env_prefix}{gap_cmd}{merge}", "  description = cc (INCLUDE_ASM) $in"]
        # a C++ unit through mwccgap: it hands the compiler a preprocessed `.c`, so the language
        # is forced with -lang c++ (mwccps2 picks the front end from the extension otherwise;
        # round 23 WP2: the pinned 2.3.3 build accepts `-lang c++`, and C++ in a .c fails without it)
        lines += ["rule ccgapp", f"  command = {env}{env_prefix}{gap_cmd} -lang c++ " + " ".join(CPP_FLAGS) + merge,
                  "  description = c++ (INCLUDE_ASM) $in"]
    lines += ["rule ld",
              f"  command = {env_prefix}{shlex.quote(str(ld_path))} -EL -T $ldscript $ldscripts -Map $ldmap -o $out",
              "  description = ld $out",
              "rule check", "  command = $checkcmd", "  description = check $in"]
    if vsrc_cmd:
        lines += ["rule vsrc", f"  command = {vsrc_cmd}", "  description = vsrc $in"]
    if report_cmd:
        lines += ["rule eereport", f"  command = {report_cmd}", "  description = report object $out"]
    lines.append("")
    lines += _version_edges(root, basename, objs, build_root=build_root, version=version, vsrc_cmd=vsrc_cmd, mwccgap=mwccgap or unit_cmd,
                            ld_scripts=ld_scripts, check=check, expected=expected, env_prefix=env_prefix, ld_path=ld_path, ldtag=ldtag,
                            asm_root=asm_root, primary_version=primary_version, elf=elf, report_cmd=report_cmd, symbols=symbols)
    return "\n".join(lines) + "\n"


def _version_edges(root, basename, objs, *, build_root, version, vsrc_cmd, mwccgap, ld_scripts, check, expected, env_prefix,
                   ld_path, ldtag, asm_root=None, primary_version=None, elf=None, report_cmd=None, symbols=None):
    """The build edges of one version: every object, the link, the check, the default target."""
    lines, gap_missing = [], []
    for o in objs:
        src, is_cpp = source_for_object(root, o, build_root)
        if src.endswith(".s"):
            lines.append(f"build {o}: as {src}")
            continue
        gap = uses_include_asm(root / src)
        # implicit inputs: the local headers and, for an INCLUDE_ASM unit, the stamp of the .s files it includes
        deps = local_headers(root, src)
        if gap:
            st = asm_stamp(root, src, f"{build_root}/stamps/{src}.asm", asm_root or (f"asm/{version}" if version else "asm"))
            if st:
                deps.append(st)
        imp = (" | " + " ".join(deps)) if deps else ""
        # the primary resolves its own VERSION_ conditionals too, in a source that has one (`#if VERSION_US` was false in the
        # primary's build: remediation-34, ps2-pack-8); a source without one compiles as it is
        vid = version or (primary_version if primary_version and "VERSION_" in (root / src).read_text(encoding="utf-8", errors="replace") else None)
        if vid and vsrc_cmd:
            vs = f"{build_root}/vsrc/{src}"
            lines += [f"build {vs}: vsrc {src}", f"  version = {vid}", f"  asmroot = {asm_root or ('asm/' + version if version else 'asm')}"]
            src = vs
        if gap:
            if mwccgap:
                lines.append(f"build {o}: {'ccgapp' if is_cpp else 'ccgap'} {src}{imp}")
                if elf and not symbols:
                    lines.append(f"  original = {elf}")
            else:
                gap_missing.append(src)
                lines.append(f"build {o}: {'ccp' if is_cpp else 'cc'} {src}{imp}")
        elif is_cpp:
            lines.append(f"build {o}: ccp {src}{imp}")
        else:
            lines.append(f"build {o}: cc {src}{imp}")
        if symbols:
            lines += [f"  original = {elf}", f"  symbols = {symbols}"]
    if gap_missing:
        raise BuildError(f"{len(gap_missing)} C file(s) carry INCLUDE_ASM but no mwccgap is configured: {', '.join(gap_missing[:4])}")
    ld_extra = list(ld_scripts)
    original, elf = elf, f"{build_root}/{basename}.elf"
    lines.append(f"build {elf}: ld {' '.join(objs)} | {build_root}/{basename}.ld {' '.join(ld_extra)}")
    lines.append(f"  ldscript = {build_root}/{basename}.ld")
    lines.append(f"  ldmap = {build_root}/{basename}.map")
    lines.append("  ldscripts = " + " ".join(f"-T {p}" for p in ld_extra))
    for obj, src in expected or ():
        lines.append(f"build {obj}: as {src}")
    if report_cmd:
        for obj, src in expected or ():
            unit = obj.replace("/expected/", "/src/", 1)[:-2]
            built = next((o for o in objs if o.startswith(unit + ".")), None)
            if built:
                lines += [f"build {obj.replace('/expected/', '/report/', 1)}: eereport {built} {obj}", f"  original = {original}"]
    if expected:
        lines.append(f"build expected{('_' + version) if version else ''}: phony " + " ".join(o for o, _s in expected))
    if check:
        # ninja expands an edge's own variables before $in and $out exist: the edge's paths go in literally
        cmd = check["cmd"].replace("$in", elf).replace("$out", check["out"])
        lines.append(f"build {check['out']}: check {elf}")
        lines.append(f"  checkcmd = {cmd}")
        lines.append(f"default {check['out']}")
    else:
        lines.append(f"default {elf}")
    return lines


# ----------------------------------------------------------------------------- the check

def load_segments(path):
    """[(vaddr, file bytes, memsz)] of every PT_LOAD segment with file data."""
    b = Path(path).read_bytes()
    if b[:4] != b"\x7fELF":
        raise BuildError(f"{path} is not an ELF")
    E = "<" if b[5] == 1 else ">"
    e_phoff, = struct.unpack_from(E + "I", b, 28)
    e_phentsize, e_phnum = struct.unpack_from(E + "HH", b, 42)
    segs = []
    for i in range(e_phnum):
        p_type, p_offset, p_vaddr, _pa, p_filesz, p_memsz, _fl, _al = struct.unpack_from(E + "IIIIIIII", b, e_phoff + i * e_phentsize)
        if p_type == 1 and p_filesz:
            segs.append((p_vaddr, b[p_offset:p_offset + p_filesz], p_memsz))
    return segs


def image(segs):
    lo = min(v for v, _, _ in segs)
    hi = max(v + len(d) for v, d, _ in segs)
    buf = bytearray(hi - lo)
    for v, d, _ in segs:
        buf[v - lo:v - lo + len(d)] = d
    return lo, hi, bytes(buf)


def compare_images(built, original, limit=20):
    """{ok, image_start, image_end, first_diff_addr, diff_count, diff_ranges, rebuilt_extent}:
    the rebuilt image read at the original's addresses over the original's extent."""
    olo, ohi, oimg = image(load_segments(original))
    bsegs = load_segments(built)
    blo, bhi, _b = image(bsegs)
    cmp_b = bytearray(len(oimg))
    for v, d, _ in bsegs:
        s = v - olo
        if s < 0 or s >= len(oimg):
            continue
        d = d[:len(oimg) - s]
        cmp_b[s:s + len(d)] = d
    ranges, count, i, n = [], 0, 0, len(oimg)
    while i < n:
        if oimg[i] != cmp_b[i]:
            j = i
            while j < n and oimg[j] != cmp_b[j]:
                j += 1
            count += j - i
            if len(ranges) < limit:
                ranges.append([f"0x{olo + i:08X}", f"0x{olo + j:08X}"])
            i = j
        else:
            i += 1
    return {"ok": count == 0 and blo == olo and bhi == ohi, "image_start": f"0x{olo:08X}", "image_end": f"0x{ohi:08X}",
            "first_diff_addr": ranges[0][0] if ranges else None, "diff_count": count, "diff_ranges": ranges,
            "rebuilt_extent": [f"0x{blo:08X}", f"0x{bhi:08X}"], "image_sha1": hashlib.sha1(bytes(cmp_b)).hexdigest()}


def image_sha1(path):
    """sha1 of an ELF's loaded image (what checksum.sha1's second line pins)."""
    return hashlib.sha1(image(load_segments(path))[2]).hexdigest()


def main(argv=None):
    """What ninja runs: `vsrc --version ID [--asm-root asm/ID] IN OUT`, IN as version ID sees it; for ee-gcc `eeunit --original ELF
    IN OUT` (ee_unit_source), `eeobj BUILT OUT` (settle_symbols), `mwlit --original ELF [--symbols FILE] BUILT` (name_literals) and `eereport --original ELF [--symbols FILE] BUILT EXPECTED OUT` (report_object). What configure runs: `split-reads YAML`."""
    import argparse
    ap = argparse.ArgumentParser(description="the build graph's command-line helpers")
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("vsrc", help="write a C file as one version sees it")
    p.add_argument("--version", required=True)
    p.add_argument("--asm-root")
    p.add_argument("src")
    p.add_argument("out")
    p = sub.add_parser("eeunit", help="write a C file carrying INCLUDE_ASM with its assembly inside, for ee-gcc")
    p.add_argument("--original", required=True)
    p.add_argument("src")
    p.add_argument("out")
    p = sub.add_parser("eeobj", help="write an object of ee-gcc's assembler as today's ld reads it")
    p.add_argument("built")
    p.add_argument("out")
    p = sub.add_parser("mwlit", help="name the pooled constants of a CodeWarrior object as the split names them, in place")
    p.add_argument("--original", required=True)
    p.add_argument("--symbols")
    p.add_argument("built")
    p = sub.add_parser("eereport", help="write a built ee-gcc unit as the report compares it with splat's")
    p.add_argument("--original", required=True)
    p.add_argument("--symbols")
    p.add_argument("built")
    p.add_argument("expected")
    p.add_argument("out")
    p = sub.add_parser("split-reads", help="what a split under YAML reads, as JSON")
    p.add_argument("yaml")
    a = ap.parse_args(argv)
    if a.cmd == "split-reads":
        print(json.dumps(split_reads(a.yaml)))
        return 0
    if a.cmd == "eereport":
        Path(a.out).parent.mkdir(parents=True, exist_ok=True)
        Path(a.out).write_bytes(report_object(a.built, a.expected, Original(a.original), a.symbols))
        return 0
    if a.cmd == "mwlit":
        for w in name_literals(a.built, a.original, a.symbols):
            print(f"{a.built}: {w}")
        return 0
    if a.cmd == "eeobj":
        Path(a.out).write_bytes(settle_symbols(Path(a.built).read_bytes()))
        return 0
    text = Path(a.src).read_text(encoding="utf-8")
    if a.cmd == "eeunit":
        try:
            new = ee_unit_source(Path.cwd(), text, Original(a.original))
        except BuildError as e:
            raise SystemExit(f"{a.src}: {e}")
        Path(a.out).parent.mkdir(parents=True, exist_ok=True)
        Path(a.out).write_text(new, encoding="utf-8")
        return 0
    try:
        new = version_source(text, a.version, a.asm_root or f"asm/{a.version}")
    except BuildError as e:
        raise SystemExit(f"{a.src}: {e}")
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    if not Path(a.out).is_file() or Path(a.out).read_text(encoding="utf-8") != new:
        Path(a.out).write_text(new, encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
