#!/usr/bin/env python3
"""download_tool.py — fetch the pinned build tools into tools/ (configure.py calls it).

Every download is checked against the sha256 in config/<SERIAL>/build.json before it is
used. Standard library only: a Debian .deb is an `ar` archive holding data.tar.*, read here
without dpkg.

    wibo       https://github.com/decompals/wibo (runs the Windows compiler on Linux)
    compiler   the pinned build of the game's compiler, Metrowerks CodeWarrior for PS2 or Sony's
               ee-gcc (decompme/compilers releases)
    binutils   the MIPS assembler and linker the project settled on (Debian's
               binutils-mipsel-linux-gnu; its as and ld need their own libbfd, found through
               LD_LIBRARY_PATH)
    mwccgap    https://github.com/mkst/mwccgap at a pinned commit, when a C file of a CodeWarrior
               game includes assembly (INCLUDE_ASM); ee-gcc takes the assembly in the source
    objdiff    objdiff-cli (https://github.com/encounter/objdiff), for `ninja report`: the
               progress report of every C file against splat's disassembly of its range
"""

import hashlib
import io
import lzma
import os
import stat
import subprocess
import sys
import tarfile
import urllib.request
from pathlib import Path


def fetch(url, sha256=None, retries=3, mirrors=()):
    """The bytes at url, else at each mirror in order; every copy is held to the pinned sha256, and a copy of other bytes moves
    on to the next URL (a package pool drops a file when its release is archived)."""
    failed = []
    for u in [url, *(mirrors or ())]:
        last = None
        for _ in range(retries):
            try:
                with urllib.request.urlopen(u, timeout=120) as r:
                    data = r.read()
                if sha256 and hashlib.sha256(data).hexdigest() != sha256:
                    raise RuntimeError(f"sha256 {hashlib.sha256(data).hexdigest()} is not the pinned {sha256}")
                return data
            except Exception as e:  # retry network errors; a hash mismatch ends this URL
                last = e
                if isinstance(e, RuntimeError):
                    break
        failed.append(f"{u}: {last}")
    raise SystemExit("download failed: " + "; ".join(failed))


def ar_members(data):
    """{name: bytes} of a System V / GNU ar archive (a .deb)."""
    if data[:8] != b"!<arch>\n":
        raise SystemExit("not an ar archive")
    out, i = {}, 8
    while i + 60 <= len(data):
        hdr = data[i:i + 60]
        name = hdr[:16].decode().strip().rstrip("/")
        size = int(hdr[48:58].decode().strip())
        out[name] = data[i + 60:i + 60 + size]
        i += 60 + size + (size & 1)
    return out


def extract_tar(blob, dest, name_hint=""):
    mode = "r:xz" if name_hint.endswith(".xz") else ("r:gz" if name_hint.endswith(".gz") else "r:*")
    with tarfile.open(fileobj=io.BytesIO(blob), mode=mode) as tf:
        for m in tf.getmembers():
            p = (dest / m.name).resolve()
            if not str(p).startswith(str(dest.resolve())):
                raise SystemExit(f"refusing to extract {m.name} outside {dest}")
        tf.extractall(dest)


def make_exec(p):
    p.chmod(p.stat().st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)


def compiler_program(cdir, cid):
    """The compiler's program under its folder, or None: ee-gcc's driver (a Linux build, or a Windows one), else mwccps2.exe."""
    if not cdir.is_dir():
        return None
    if cid.startswith("ee-gcc"):
        return next((p for p in (cdir / "bin" / "ee-gcc", cdir / "bin" / "ee-gcc.exe") if p.is_file()), None)
    return next(iter(sorted(cdir.rglob("mwccps2.exe"))), None)


def ensure_all(tools, specs, compiler, mwccgap=None, offline=False):
    """{wibo, mwcc or cc, as, ld, binutils_lib, mwccgap}: absolute paths, downloading what is missing."""
    tools.mkdir(parents=True, exist_ok=True)
    out = {}
    # the compiler
    gcc = compiler["id"].startswith("ee-gcc")
    cdir = tools / "compilers" / compiler["id"]
    exe = compiler_program(cdir, compiler["id"])
    if exe is None:
        if offline:
            raise SystemExit(f"tools/compilers/{compiler['id']} missing (run without --no-download)")
        print(f"download: compiler {compiler['id']}")
        cdir.mkdir(parents=True, exist_ok=True)
        extract_tar(fetch(compiler["url"], compiler.get("sha256")), cdir, compiler["url"])
        exe = compiler_program(cdir, compiler["id"])
        if exe is None:
            raise SystemExit(f"no {'bin/ee-gcc' if gcc else 'mwccps2.exe'} in {compiler['url']}")
    out["cc" if gcc else "mwcc"] = exe
    # wibo, which runs a Windows compiler
    if exe.suffix != ".exe":
        return dict(out, **ensure_binutils(tools, specs, offline))
    w = tools / "wibo"
    if not w.is_file():
        if offline:
            raise SystemExit("tools/wibo missing (run without --no-download)")
        print(f"download: wibo {specs['wibo'].get('version', '')}")
        w.write_bytes(fetch(specs["wibo"]["url"], specs["wibo"].get("sha256")))
        make_exec(w)
    out["wibo"] = w
    out.update(ensure_binutils(tools, specs, offline))
    # mwccgap, only when the sources need it
    if mwccgap and not gcc and uses_include_asm(tools.parent / "src"):
        gdir = tools / "mwccgap"
        if not (gdir / "mwccgap.py").is_file():
            if offline:
                raise SystemExit("tools/mwccgap missing (run without --no-download)")
            print(f"download: mwccgap {mwccgap['commit'][:10]}")
            subprocess.run(["git", "clone", "-q", mwccgap["url"], str(gdir)], check=True)
            subprocess.run(["git", "-C", str(gdir), "checkout", "-q", mwccgap["commit"]], check=True)
        # the fixes the build applies to mwccgap (dps2build.patch_mwccgap: v2 jump-table labels, v3 the temporary file, v4 the placeholders)
        import dps2build
        try:
            dps2build.patch_mwccgap(gdir)
        except dps2build.BuildError as e:
            raise SystemExit(str(e))
        out["mwccgap"] = gdir / "mwccgap.py"
    return out


def ensure_binutils(tools, specs, offline=False):
    """{as, ld, binutils_lib, objdiff}: the assembler and linker of the pinned Debian package, and objdiff-cli when it is pinned."""
    out = {}
    bspec = specs["binutils"]
    bdir = tools / "binutils"
    prefix = bspec.get("bin_prefix", "usr/bin/mipsel-linux-gnu-")
    if not (bdir / (prefix + "as")).is_file():
        if offline:
            raise SystemExit("tools/binutils missing (run without --no-download)")
        print(f"download: binutils {bspec.get('version', '')}")
        members = ar_members(fetch(bspec["url"], bspec.get("sha256"), mirrors=bspec.get("mirrors")))
        data = next((k for k in members if k.startswith("data.tar")), None)
        if data is None:
            raise SystemExit("no data.tar in the binutils package")
        bdir.mkdir(parents=True, exist_ok=True)
        extract_tar(members[data], bdir, data)
    for tool in ("as", "ld", "objcopy"):
        p = bdir / (prefix + tool)
        if p.is_file():
            make_exec(p)
    out["as"], out["ld"] = bdir / (prefix + "as"), bdir / (prefix + "ld")
    out["binutils_lib"] = bdir / bspec.get("lib", "usr/lib/x86_64-linux-gnu")
    # objdiff-cli, for `ninja report`
    ospec = specs.get("objdiff") or {}
    if ospec.get("url"):
        o = tools / "objdiff-cli"
        if not o.is_file():
            if offline:
                raise SystemExit("tools/objdiff-cli missing (run without --no-download)")
            print(f"download: objdiff-cli {ospec.get('version', '')}")
            o.write_bytes(fetch(ospec["url"], ospec.get("sha256")))
            make_exec(o)
        out["objdiff"] = o
    return out


def uses_include_asm(src):
    # every C and C++ unit: a C++ translation unit is unit_<ADDR>.cpp
    for p in [q for q in src.rglob("*") if q.suffix in (".c", ".cp", ".cpp", ".cc")] if src.is_dir() else []:
        if "INCLUDE_ASM(" in p.read_text(encoding="utf-8", errors="replace"):
            return True
    return False


if __name__ == "__main__":
    print(__doc__)
    sys.exit(0)
