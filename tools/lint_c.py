#!/usr/bin/env python3
"""lint_c.py — flag C that matches but is not what a programmer writes (the PS2 pack's lint verb).

    python3 tools/lint_c.py --repo . [FILE ...] [--json]      (from a target or public repository's root: the contributor copy)
    python3 platforms/ps2-mwcc/scripts/lint_c.py --target <slug> [FILE ...] [--json]   (from the project folder; the pack's verb)

The shared rules every pack implements (platforms/CONTRACT.md): process-comment, trace-leftover (a printf-family call the
function's draft beside it, wip/<fn>/draft.c or m2c.c, does not have), fake-body-unexplained, placeholder-left (TODO, FIXME,
XXX, ??? in a comment; an m2c placeholder identifier M2C_*). Ported from the PS2 project's lint_c.py (remediation 7 and later
rounds there; the K-numbers in its comments are that project's: K1 is this pack's knowledge/primer.md, K9 its cookbook.md).

A matching decompilation is judged by two things: the object is byte-identical, and
the C reads as the original could have been written. The first is `ledger.py mark`'s
gate. This script is the check for the second, on the constructs the community
rejects as "fakematching" (a cast of an element address to a second, overlapping
struct; byte arithmetic on a pointer to reach a field; reinterpreting an lvalue
through a pointer cast; inline asm). Default scope: every C and C++ source under src/
(`.c`, and `.cp`, `.cpp`, `.cc` — the extension is what selects CodeWarrior's C++ front
end; a C++ translation unit is `unit_<ADDR>.cpp`, remediation 30) and include/**/*.h;
FILE arguments narrow it (a wip attempt before `mark`, say).

Rules (error): overlay-cast, byte-offset, reinterpret-lvalue, inline-asm, do-while-zero, fixed-address (an address of the
program written as a number and cast to a pointer, where a global belongs),
typedef-redeclare, process-comment, fake-body-unexplained, member-offset, invented-name (a type or member
declared outside the placeholder forms with no checked record, where a ledger is; remediation 2026-10-20-remediation-38;
and an `inline` helper a file defines under another name than inline_<ADDR>, which no record can back; remediation-147),
call-arity (a call whose argument count differs from the definition src/ holds of its callee, or, where src/ holds none, a call that
passes fewer arguments than the callee's assembly under asm/ reads; remediation-176), void-result (a call that
reads the result of a function src/ defines void, or a void definition whose result a caller still kept as assembly reads; both remediation 2026-11-07-remediation-105, the section above lint_file),
register-name (a decompiler's
register or stack temporary kept as a name: temp_v0, var_s0, phi_a1, saved_reg_s0, sp1C; remediation 2026-10-17-remediation-34; a local
declared tmp or temp, remediation 2026-10-17-remediation-35)
(a struct member named for an offset, `unk_1EC`, that its declaration puts elsewhere;
remediation 19). byte-offset has two spellings: the cast on the expression,
`(u8 *)p + 0x1c`, and the cast on the declaration, `*(s32 *)(p + 0x5D0)` with `p`
declared `char *` / `u8 *` / `void *` in the function or at file scope — m2c's seed for
an argument it cannot type (remediation 30, fate-unlimited-codes-jp run
2026-09-30-024 F-2).
Rules (advisory, need an evidence note in the ledger): volatile, goto, vu0-asm, fpu-asm,
kernel-asm, register-local, assign-in-condition, self-extern, register-pin, fake-body, float-bits (a member
assigned a float's bits as a hex integer, 0x3F800000 for 1.0f; remediation 2026-10-20-remediation-38),
extern-redeclare (one data object declared twice in a file, spelled differently; remediation 2026-10-15-remediation-19),
comment-named-field (a comment above a struct says what an offset holds while its member keeps the placeholder;
remediation 2026-10-15-remediation-20), pooled-float (an `extern f32` whose word in the original's small data is a constant nothing
writes: the author's float literal; pooled_c.py, in the workbench alone; remediation 2026-12-24-remediation-217),
dropped-argument (a definition that takes fewer parameters than its callers in assembly hand over; signature_c.py, in the workbench
alone; remediation 2026-12-24-remediation-220). byte-offset's third spelling, the escape: a byte pointer plus or minus a
constant returned, assigned or passed on (`return p + 0x10;`), unless the function subscripts it or steps it.
(the full list with severities is RULES below and lint_text(); remediation 33, audit K33-8).

The one asm form that is not an error is a VU0 macro-mode block (remediation 10,
stretch-panic-usa run 007 F-2): a CodeWarrior `asm { ... }` block whose every
instruction is a COP2 instruction (`lqc2`, `sqc2`, `cfc2`, `ctc2`, `qmfc2`, `qmtc2` —
the four transfers also with the interlock suffix `.ni`/`.i` the assembler prints,
remediation 22 — and the `v*` vector ops). The pinned compiler has no C spelling for
those instructions — the block over `register` locals is the only source form it
accepts (K9 C3) — so such a block is reported as `vu0-asm` (advisory) on its
first line. One COP1 transfer per scalar belongs to that form (remediation 22,
stretch-panic-usa run 018 F-3): `mfc1 <gpr>, <f32>` whose GPR a later `qmtc2 <gpr>,
vfN` in the same block moves into VU0 (the libvu0 scale shape), and its mirror,
`mtc1 <gpr>, <f32>` whose GPR an earlier `qmfc2 <gpr>, vfN` took out of it. An
`mfc1`/`mtc1` whose GPR is no such transfer's operand in the block, or is written again
in between, stays foreign. A `nop`, and `.set noreorder` / `.set reorder` around the
scalar transfer, belong to the block as well (remediation 28, stretch-panic-usa run
2026-09-30-023 F-1: without the directive pair the pinned assembler adds a hazard nop the
target does not have); the block still needs a COP2 instruction. So does the MMI transpose
(remediation 34, stretch-panic-usa run 2026-09-30-029 F-1): a `pextlw`/`pextuw`/`pcpyld`/
`pcpyud` whose result a later `qmtc2` in the block moves into VU0 — directly or through
another of the four — and an `lq` that loads a row one of them reads. The pinned 2.3.3 has
no C spelling for them (`_pextlw` is a `jal`; K1 §6 item 12). Since remediation-32 (fate run
2026-10-17-040 F-2, stretch-panic run 2026-10-17-039 F-2) the block's GPR side belongs to it as well:
the `lw`/`lwu`/`ld` words and the `dsll32`/`or` that pack a vector into a `qmtc2`, the `dsrl32`/MMI
unpack of a `qmfc2` result, the `sw`/`sd`/`sq` of a value on either path (the transposed rows
included), a word copied through one GPR by a load and the store right after it, and `.set noat` /
`.set at`. Since remediation-215 so do the `pextlb`/`pextlh` that widen a colour's bytes into a `qmtc2` and the `ppach`/`ppacb` that
pack a `qmfc2` result into bytes. On fate's 3.0.1 the MMI intrinsics compile, but its target moves the vector through `$at`,
which the compiler never allocates (the C spelling 32.48; the round's `probe/`). An `lq` straight
into a `qmtc2` and any other GPR op stay foreign.
The second such form is a COP1 float-to-int block (remediation 17, run
2026-09-19-015 F-4): a block whose every instruction is in the conversion set
(`cvt.w.s`, `cvt.s.w`, `trunc.w.s`, `round.w.s`, `ceil.w.s`, `floor.w.s`, and the
`mfc1`/`mtc1` that move the value in and out). The pinned 2.3.3 build compiles every
C spelling of `(int)f` to a `jal` to the `fptosi` helper — seven spellings across
seven flag sets, and C++ too — while the image inlines `0x46000024` at all 31 of its
conversion sites, so the block is the only source form that reaches those bytes under
the pinned build (K9 C12). Reported as `fpu-asm` (advisory). So is a block of the FPU's
`min.s` and `max.s` (remediation 2026-12-19-remediation-193, stretch-panic run 2026-12-19-064
F-2): both pinned builds compile a C clamp to compares and branches, and 58 unmatched
functions of stretch-panic hold the instructions. Either form may carry the `nop` the target has.
On a 2.x pin so is a block of `sqrt.s`: those builds compile `sqrtf(x)` to a call, whatever the function is named, and the
builds of the 3.x line write the instruction for the call, so there the block stays an error.
The third form is the EE kernel macro block (remediation 28, fate-unlimited-codes-jp run
2026-09-30-022 F-1): `sync` (`.l`/`.p`), `ei`, `di` and nothing else — the SDK's
ExitHandler() at the end of an interrupt handler, and EI()/DI(). Reported as `kernel-asm`
(advisory).
The one asm FUNCTION that is not an error is the VU0 float return (remediation 33,
stretch-panic-usa run 2026-09-30-027 F-1): `asm f32 f(...) { ... }` whose body is the VU0
form above and ends `jr ra` with the result's `mtc1 g, f0` in the delay slot, paired with an
earlier `qmfc2 g, vfN`. The pinned compiler keeps a block's `mtc1` ahead of the `jr` and puts
a `nop` in the slot, so no block or C spelling reaches those bytes (K1 §6 item 11). Reported as
`vu0-asm` (advisory).
A block with any other instruction inside, a GNU `asm(...)` / `__asm__(...)`
statement, and any other CodeWarrior `asm` function are `inline-asm` (error).

A game compiled by ee-gcc (remediation 2026-12-22-remediation-202; the repository's pinned compiler says so) has the other
spelling: ee-gcc knows only GNU's statement, `__asm__ __volatile__ ("..." : outputs : inputs : clobbers)`. There such a
statement is judged as the block is above, by the instructions of its template: all COP2 is `vu0-asm`, `min.s`/`max.s` is
`fpu-asm`, `sync`/`ei`/`di` is `kernel-asm`, and anything else is `inline-asm` (error), a float conversion included, since ee-gcc
compiles the plain cast inline. `abs.s`, `sqrt.s` and a truncation whose value stays in the FPU (`cvt.w.s` with the `cvt.s.w` of
its result, and a `mfc1` that reads it on the way) are `fpu-asm` too, and so are a conversion through an FPU register the statement names itself and the `mtc1` of a value that the VU0 statement
before it wrote. A `long` is 8 bytes there (CodeWarrior's is 4), which `member-offset` counts with.

Readability debt at bank time (round 26, WP8; BFM's inversions in this project's terms):
`register-pin` (advisory) — a function whose body keeps a `register` declaration, or an
`asm { }` block of nothing but register-to-register moves and `nop`s, used only to force
the allocation order; reported once per function, on the function's line, with the pinned
lines listed. `fake-body` (advisory) — the `// !FAKE: <why>` marker above or inside a
function whose body is kept only because it matches (the convention, K2 §4b: the reason
after the colon names what a programmer would have written); `fake-body-unexplained`
(error) when the reason is missing. `readability_debt(text)` returns the pinned and the
fake function names; `progress.py` publishes them as `pinned_functions` / `fake_bodies`.
Nothing is unbanked over either: it is a published debt, counted.

Prints `path:line: rule: source line`; exit 0 clean, 1 error findings, 2 usage.
`ledger.py mark` runs the error rules on the C it accepts and records the findings on
the match record (`match.lint`) with a note, so S8 consolidate finds them;
`progress.py` counts matched records that carry findings.
"""

import argparse
import bisect
import functools
import json
import re
import struct
import sys
from pathlib import Path

CAST_TYPE = r"\(\s*(?:const\s+)?(?:struct\s+)?[A-Za-z_]\w*\s*\*+\s*\)"
BYTE_TYPE = r"\(\s*(?:const\s+)?(?:u8|s8|char|unsigned\s+char|signed\s+char)\s*\*\s*\)"
# every C and C++ source the build compiles (dps2_common.CPP_SUFFIXES; this file ships
# alone as tools/lint_c.py, so it carries its own copy)
SOURCE_SUFFIXES = (".c", ".cp", ".cpp", ".cc")
# byte-offset, the declaration spelling (remediation 30, fate run 2026-09-30-024 F-2): a name
# declared a byte pointer (`char *p`, `u8 *arg0`, `void *q`; not `char **`, not `char *f(`)...
BYTE_DECL = re.compile(r"(?<![\w*])(?:const\s+)?(?:u8|s8|char|unsigned\s+char|signed\s+char|void)\s*\*\s*"
                       r"(?:const\s+)?([A-Za-z_]\w*)\b(?!\s*\()")
# ...then read as another type at a byte count from it: `(T *)(p + 0x5D0)`, `(T *)(p - n)`
BYTE_PTR_USE = re.compile(r"\(\s*(?:const\s+)?(?:struct\s+)?([A-Za-z_]\w*)\s*\*+\s*\)\s*\(\s*([A-Za-z_]\w*)\s*[+-]\s*"
                          r"(?:0[xX][0-9A-Fa-f]+|\d+|[A-Za-z_]\w*)")
BYTE_CASTS = {"u8", "s8", "char", "void"}  # a cast back to bytes reinterprets nothing

RULES = [
    # ((Ent *)&D_x[i])->f  — an element address re-typed as a different, overlapping struct
    # (a cast to a byte pointer re-types nothing: `stream->read((char *)&score[0], 160)`; bytes counted from it are byte-offset's)
    ("overlay-cast", "error", re.compile(r"(?!" + BYTE_TYPE + r"|\(\s*(?:const\s+)?void\s*\*\s*\))" + CAST_TYPE + r"\s*&\s*[A-Za-z_]\w*\s*\[")),
    # (u8 *)p + 0x1c, (char *)this + 1  — bytes counted from a pointer to reach a field
    # (`*(u8 *)a - *(u8 *)b` subtracts two bytes read, and `(char *)img + img->dataoffset` follows an offset the data itself holds)
    ("byte-offset", "error", re.compile(r"(?<!\*)" + BYTE_TYPE + r"\s*\(?\s*[A-Za-z_][\w>.-]*\s*\)?\s*[+-]\s*"
                                        r"(?:0[xX][0-9A-Fa-f]+|\d+|[A-Za-z_]\w*\b(?!\s*(?:->|\.)))")),
    # s->pad_28 + 0x34, &o.pad_34  — a padding member is bytes no code reaches (K1 §4), so code that reaches one counts
    # bytes to a field (fate run 2026-10-23-050 F-2 and F-3: memset(s->pad_28 + 0x34, 0, 0x34) and pad_34 passed by
    # address linted clean; both rewritten as members at 100)
    ("byte-offset", "error", re.compile(r"(?:->|\.)\s*(?:pad|padding|filler|reserved|unused|dummy)(?:_?[0-9A-Fa-f]+)?\b")),
    # *(int *)&x  — an lvalue read through another type
    ("reinterpret-lvalue", "error", re.compile(r"\*\s*" + CAST_TYPE + r"\s*&\s*[A-Za-z_]")),
    ("inline-asm", "error", re.compile(r"(?<![\w.])(?:__asm__|__asm|asm)\s*(?:(?:__volatile__|__volatile|volatile)\s*)?\(")),
    # *(s32 *)0x460004, ((s32 *)0x460004)[i]  — an address of the program (0x100000 to 0x1FFFFFF) as a number, where a global
    # belongs. A hardware register (0x1000xxxx, 0x1200xxxx) and the scratchpad (0x7000xxxx) lie outside that range
    ("fixed-address", "error", re.compile(r"\*\s*\)\s*\(?[^();,]*?\b0[xX]0*(?:1[0-9A-Fa-f]{6}|[1-9A-Fa-f][0-9A-Fa-f]{5})[uUlL]*\b")),
    ("volatile", "advisory", re.compile(r"\bvolatile\b")),
    ("goto", "advisory", re.compile(r"\bgoto\b")),
    # community-alignment rules (remediation 20): the shapes the decomp community names as
    # machine-made C (zeldaret/tww "Avoid Ghidra-isms"; permuter debris)
    ("do-while-zero", "error", re.compile(r"\bwhile\s*\(\s*0\s*\)")),
    ("register-local", "advisory", re.compile(r"^\s*register\b")),
    ("assign-in-condition", "advisory", re.compile(r"\b(?:if|while)\s*\((?:[^()]|\([^()]*\))*?(?<![=!<>+\-*/%&|^])=(?!=)")),
    # a decompiler's register or stack temporary kept as a name (m2c's temp_v0, var_s0, phi_a1, saved_reg_s0, sp1C): the
    # readability gate every pack carries (50-readability-gates; K1 §12), which this lint lacked (remediation 2026-10-17-
    # remediation-34, ps2-pack-4: 13 such names stood in accepted stretch-panic and fate source)
    ("register-name", "error", re.compile(r"\b(?:temp|var|phi|saved_reg)_(?:[avtsk][0-9]|at|ra|fp|gp|sp|lo|hi|f[0-9]{1,2})(?:_[0-9]+)?\b"
                                          r"|\bsp[0-9A-F]{2,4}\b")),
    # a local declared `tmp` or `temp` (K1 §4: "tmp is not a name"); the declaration is the place to name it, and a string
    # literal holding the word never matches (stretch-panic run 2026-10-17-042 F-1: 3 such locals in accepted source)
    ("register-name", "error", re.compile(r"^\s*(?:(?:const|struct|unsigned|signed|static)\s+)*(?!(?:return|else|case|goto|do|sizeof)\b)[A-Za-z_]\w*\s*\**\s*"
                                          r"\b(?:tmp|temp)[0-9]*\s*[;=,\[]")),
]

# the shared rules of the contract the PS2 project's lint did not carry (remediation 2026-10-14-remediation-16, the migration):
# a placeholder a draft or an operator left, and a debug print the function's draft does not have
PLACEHOLDER = re.compile(r"\b(?:TODO|FIXME|XXX)\b|\?\?\?")
MACRO = re.compile(r"^[ \t]*#[ \t]*define\b(?:\\\n|[^\n])*", re.M)
M2C_PLACEHOLDER = re.compile(r"\bM2C_[A-Z_]+\b")
TRACE_CALL = re.compile(r"\b(?:printf|scePrintf|sceDevConsPrintf|puts|Kprintf)\s*\(")

# A basic type re-declared in a source file instead of taken from include/types.h
# (remediation 20: 27 matched files carried their own `typedef unsigned char u8;` block).
TYPEDEF_REDECLARE = re.compile(r"^\s*typedef\s+[\w\s]+?\s+(u8|u16|u32|u64|u128|s8|s16|s32|s64|s128|f32|f64)\s*;", re.M)
# A comment that narrates the pipeline instead of the code: run and round ids, knowledge-file
# sections, friction ids, calibration candidates, tool names (remediation 20; the community
# asks that machine output stay out of comments — doldecomp/melee CONTRIBUTING).
# the pipeline in a comment: a run, an attempt, a score, a knowledge file (K1-K9), a script or project file, a tool name
# (remediation 2026-10-16-remediation-24, fate run 2026-10-16-032 F-7: an evidence sentence carried "the pack's synonym" and
# "sce-symbol-scanner data via PS2Recomp" into source; K9 escaped `K[1-8]`). `retried` is not on it: the game's own loops
# retry a load (stretch-panic run 2026-10-16-038 F-1), and the one narration that used it also named its run. The core's
# K1 §6 words `matched` and `normalizer` are on it ("no matched function reads either member" is the pipeline's state, not
# the game's), and a K-file by name (`K4-schemas`); `matching arg1` and `unmatched` stay the game's words (remediation
# 2026-10-17-remediation-37, redakai run 2026-10-17-043 F-3)
PROCESS_COMMENT = re.compile(r"\brun \d{3,}\b|\bruns?/|\bwip/|\b\d{4}-\d{2}-\d{2}-\d{3,}\b|\bK[1-9]\s*§?\s*\d|\bcalibration candidate\b|\bremediation\b"
                             r"|\bmatched\b|\bnormali[sz]ers?\b|\bK[1-9]-"
                             r"|\bF-\d+\b|\b(?-i:RUN-)|\b[A-Za-z_]\w*\.py\b|\bpermuter\b|\battempt[- ]#?\d|\bMatchRunner\b"
                             r"|\bobjdiff\b|\bscor(?:e|ed)(?: at)?\s*[:=]?\s*\d{2,3}\b|\bmatch\w*\s+(?:at\s+)?\d{1,3}(?:\.\d+)?\s?%"
                             r"|\b\d{1,3}(?:\.\d+)?\s?%\s+match|\breference/|\b(?:MANIFEST|pack)\.json\b|\bthe pack'?s\b"
                             r"|\bGhidra\b|\bPS2Recomp\b|\bsce-symbol-scanner\b|\bm2c\b|\bmwccgap\b", re.I)
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
FUNC_DEF = re.compile(r"\b([A-Za-z_]\w*)\s*\([^;{}()]*(?:\([^()]*\)[^;{}()]*)*\)\s*\{")
# `extern` the storage class on a function this file defines — not the C++ linkage
# specification `extern "C"`, which a .cp function needs to keep its symbol unmangled,
# on the definition or on a declaration before it (K1 §12; remediation 22, run 018 F-5).
# `[ \t]*`, not `\s*`: `\s` let the match start on a blank line above and put the
# finding one line early.
EXTERN_FUNC = re.compile(r'^[ \t]*extern\b(?![ \t]*"C(?:\+\+)?")[^;]*?\b([A-Za-z_]\w*)\s*\(', re.M)
EXTERN_DATA = re.compile(r'^[ \t]*extern\b(?![ \t]*"C(?:\+\+)?")([^;(]*?)\b([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*);', re.M)
NOT_FUNCS = {"if", "while", "for", "switch", "return", "sizeof", "do", "else"}

# CodeWarrior's block form, `asm { ... }` (the paren form above is GNU's, which the
# pinned mwccps2 does not accept). The block is one finding on its opening line.
ASM_BLOCK = re.compile(r"(?<![\w.])(?:__asm__|__asm|asm)\s*(?:volatile\s*)?\{")
# a CodeWarrior asm function: `asm void f(...)` / `asm int f(...)`
ASM_FUNC = re.compile(r"(?<![\w.])asm\s+[A-Za-z_][\w\s\*]*\b[A-Za-z_]\w*\s*\(")
# COP2 (VU0 macro mode): the vector-unit loads/stores and moves, and every `v*` op. The
# four GPR<->VU0 transfers take the interlock suffix the assembler prints (`qmtc2.ni`,
# `ctc2.i`): 153 of stretch-panic-usa's 291 COP2 functions and 16 of fate's 28 carry one
# (remediation 22, run 018 F-2). match.py imports this definition.
COP2_MNEMONIC = re.compile(r"^(?:lqc2|sqc2|(?:cfc2|ctc2|qmfc2|qmtc2)(?:\.n?i)?|v[a-z0-9]+(?:\.[xyzw]{1,4})?)$", re.I)
# the scalar transfer (remediation 22, run 018 F-3): an FPU value reaches a VU0 register
# only through a GPR, so the block carries one COP1 move per scalar, paired with a
# quadword transfer through that GPR
QMTC2 = re.compile(r"^qmtc2(?:\.n?i)?$", re.I)
QMFC2 = re.compile(r"^qmfc2(?:\.n?i)?$", re.I)
GPR_WRITERS = re.compile(r"^(?:mfc1|(?:qmfc2|cfc2)(?:\.n?i)?)$", re.I)
# the four EE MMI ops of the sceVu0 matrix transpose (remediation 34, stretch-panic-usa run
# 2026-09-30-029 F-1): part of a VU0 block only on their way into a qmtc2 (mmi_transfers)
MMI_TRANSPOSE = re.compile(r"^(?:pextlw|pextuw|pcpyld|pcpyud)$", re.I)
# the unpack of a colour's bytes on their way into a qmtc2 and the pack of a qmfc2 result into bytes, each against $zero
# (remediation-215, persona-4 run 2026-12-24-013 F-3: func_004865C0, 276 of 276 bytes; 660 pextlb and 296 ppacb in its image)
MMI_UNPACK_BYTES = re.compile(r"^pext[lu][bh]$", re.I)
MMI_PACK_BYTES = re.compile(r"^ppac[bhw]$", re.I)
ZERO_REG = re.compile(r"^(?:zero|r?0)$")
# the GPR side of a VU0 block (remediation 2026-10-17-remediation-32: fate run 2026-10-17-040 F-2, stretch-panic run
# 2026-10-17-039 F-2): the words a vector is packed from on its way into a qmtc2 (`lwu` x3, `dsll32`/`or`, `pcpyld`), the
# unpack of a qmfc2 result (`dsrl32`, `pcpyud`) and the stores of a vector's words or rows (vector_stores), and a word copied
# through one GPR (word_copies)
VEC_PACK = re.compile(r"^(?:dsll32|or)$", re.I)
VEC_UNPACK = re.compile(r"^(?:dsrl32|pextlw|pextuw|pcpyld|pcpyud)$", re.I)
WORD_LOAD = re.compile(r"^(?:lw|lwu|ld|lq)$", re.I)
WORD_STORE = re.compile(r"^(?:sw|sd|sq)$", re.I)
LOAD_STORE = {"lw": "sw", "lwu": "sw", "ld": "sd", "lq": "sq"}
# COP1 float<->int conversion (remediation 17): the conversion itself, plus the moves
# that carry the value between an FPU register and a GPR. `mfc1`/`mtc1` alone are NOT a
# conversion block — COP1_CONV_ONLY is what makes one of these a conversion rather than
# a hand-written register shuffle, which stays `inline-asm` (error).
COP1_CONV_ONLY = re.compile(r"^(?:cvt\.[ws]\.[ws]|trunc\.w\.[sd]|round\.w\.[sd]|ceil\.w\.[sd]|floor\.w\.[sd])$", re.I)
COP1_CONV_MNEMONIC = re.compile(r"^(?:cvt\.[ws]\.[ws]|trunc\.w\.[sd]|round\.w\.[sd]|ceil\.w\.[sd]|floor\.w\.[sd]|mfc1|mtc1)$", re.I)
# the FPU's minimum and maximum (remediation 2026-12-19-remediation-193, stretch-panic run 2026-12-19-064 F-2): a C clamp is
# compares and branches on both pinned builds, so a block of them is `fpu-asm` as well
COP1_MINMAX = re.compile(r"^(?:min|max)\.s$", re.I)
# FPU instructions ee-gcc does not write for the C that means the same: `fabsf`, `sqrtf` and `(float)(int)f` compile to other bytes
# (SSX 3: 75, 63 and 12 functions stop matching when the C takes the place of the helper's asm)
COP1_ONE = re.compile(r"^(?:abs|sqrt)\.s$", re.I)
COP1_SQRT = re.compile(r"^sqrt\.s$", re.I)      # no C reaches it under CodeWarrior's 2.x builds (sqrt_is_a_call)
# EE kernel macro instructions (remediation 28, fate-unlimited-codes-jp run 2026-09-30-022 F-1):
# the SDK's ExitHandler() (`sync; ei`) at the end of an INTC handler, and EI()/DI(). No C
# spelling emits them, so a block of nothing else is reported as `kernel-asm` (advisory).
KERNEL_MNEMONIC = re.compile(r"^(?:sync(?:\.[lp])?|ei|di)$", re.I)


# GNU's statement form (ee-gcc's only one): `__asm__ __volatile__ ("template" : outputs : inputs : clobbers)`
GNU_ASM = re.compile(r"(?<![\w.])(?:__asm__|__asm|asm)\s*(?:(?:__volatile__|__volatile|volatile)\s*)?\(")
ASM_TEXT_ESCAPES = {"n": "\n", "t": "\t", '"': '"', "\\": "\\"}


def pinned_compiler(repo):
    """The id of the repository's pinned compiler, or "": the workbench's config/toolchain.json, the public repository's
    config/<SERIAL>/build.json."""
    cfg = Path(repo) / "config"
    for p in [cfg / "toolchain.json", *sorted(cfg.glob("*/build.json"))]:
        try:
            doc = json.loads(p.read_text(encoding="utf-8"))
        except (OSError, ValueError):
            continue
        cid = doc.get("compiler_id") or doc.get("version") if p.name == "toolchain.json" else (doc.get("compiler") or {}).get("id")
        if cid:
            return str(cid)
    return ""


def is_gcc_repo(repo):
    """Whether the repository's pinned compiler is an ee-gcc build."""
    return pinned_compiler(repo).startswith("ee-gcc")


def sqrt_is_a_call(repo):
    """Whether the pinned compiler is a CodeWarrior build of the 2.x line, which compiles `sqrtf(x)` to a call (measured on
    2.3.3); 3.0.1 writes `sqrt.s` for it."""
    return bool(re.match(r"mwcps2-2\.", pinned_compiler(repo)))


def gnu_asm_statements(text):
    """[(first line, last line, [(mnemonic, [operand, ...])])] for every GNU asm statement in comment-stripped text: the
    instructions of its template, the string literals before the first `:`."""
    out = []
    for m in GNU_ASM.finditer(text):
        i, depth, template, open_ = m.end(), 1, [], True
        while i < len(text) and depth:
            ch = text[i]
            if ch == '"':
                i += 1
                while i < len(text) and text[i] != '"':
                    if text[i] == "\\" and i + 1 < len(text):
                        i += 1
                        ch = ASM_TEXT_ESCAPES.get(text[i], text[i])
                    else:
                        ch = text[i]
                    if open_:
                        template.append(ch)
                    i += 1
            elif ch == ":" and depth == 1:
                open_ = False
            else:
                depth += {"(": 1, ")": -1}.get(ch, 0)
            i += 1
        out.append((line_at(text, m.start()), line_at(text, i), _statements("".join(template))))
    return out


def fpu_statement(mn):
    """A statement an `fpu-asm` block may hold: the conversions with their moves, min.s/max.s, and the `nop` between two of
    them (the 2.3.3 assembler adds it itself, the 3.0.1 one does not)."""
    return bool(COP1_CONV_MNEMONIC.match(mn) or COP1_MINMAX.match(mn)) or mn.lower() == "nop"


def fpu_only(stmts):
    """Whether a GNU statement holds only what ee-gcc writes for no C: `abs.s` or `sqrt.s`, or a truncation that stays in the FPU,
    `cvt.w.s f, x` with the `cvt.s.w` of the same register after it and at most a `mfc1` that reads it between the two, or a
    conversion to an integer through a register it names itself (`cvt.w.s $f4, x` and `mfc1 r, $f4`: a library's own helper,
    where a cast takes the first free register). Any other conversion alone is a cast, which the compiler writes itself."""
    rows = [(mn.lower(), ops) for mn, ops in stmts if mn.lower() != "nop"]
    if len(rows) == 1:
        return bool(COP1_ONE.match(rows[0][0]))
    if len(rows) == 2 and rows[0][0] in ("cvt.w.s", "trunc.w.s") and rows[1][0] == "mfc1" and rows[0][1]:
        return bool(re.fullmatch(r"\$?f\d+", rows[0][1][0])) and rows[1][1][1:] == rows[0][1][:1]
    if len(rows) not in (2, 3) or rows[0][0] != "cvt.w.s" or rows[-1][0] != "cvt.s.w" or not rows[0][1]:
        return False
    whole = rows[0][1][0]
    return rows[-1][1][1:] == [whole] and all(mn == "mfc1" and ops[1:] == [whole] for mn, ops in rows[1:-1])


ASM_OPERANDS = re.compile(r'"([^"]*)"\s*\(\s*([A-Za-z_]\w*)\s*\)')


def vu0_move_apart(text, before, here):
    """Whether the statement on the lines `here` (first, last) is the one `mtc1` of a value that the VU0 statement on `before`
    wrote: one transfer in two statements, which lets the compiler put an instruction between them."""
    def operands(span):
        return ASM_OPERANDS.findall("\n".join(text.splitlines()[span[0] - 1:span[1]]))
    read = {v for c, v in operands(here) if not c.startswith(("=", "+"))}
    return bool(read & {v for c, v in operands(before) if c.startswith("=")})


def vu0_neutral(mn, ops):
    """A statement a VU0 block, or a block of the FPU's conversions, may carry besides its own instructions and the scalar transfer
    (remediation 28, stretch-panic-usa run 2026-09-30-023 F-1): `nop` (padding the target
    carries, 112 of 112 bytes on func_00121A60 with it) and `.set noreorder` / `.set reorder`,
    which keep the pinned assembler from putting a hazard nop between `mfc1 g, f` and
    `qmtc2 g, vfN` (36 of 36 bytes on func_0012EE90 and func_0012EA50 with the pair scoped), and `.set noat` / `.set at`
    around a block that moves a vector through `$at` (fate's func_00302978, 100 with the pair; remediation-32). A conversion needs the pair as
    well where the compiler would move the code around it: stretch-panic's func_001278A0 scores 100 with it and 34 without (remediation-248)."""
    low = mn.lower()
    return low == "nop" or (low == ".set" and ops in (["reorder"], ["noreorder"], ["at"], ["noat"]))


def asm_statements(text):
    """(line_no, [(mnemonic, [operand, ...])]) for every `asm { ... }` block in
    comment-stripped text; operands lower-cased, a leading `$` dropped."""
    out = []
    for m in ASM_BLOCK.finditer(text):
        depth, i = 0, m.end() - 1
        while i < len(text):
            if text[i] == "{":
                depth += 1
            elif text[i] == "}":
                depth -= 1
                if depth == 0:
                    break
            i += 1
        out.append((line_at(text, m.start()), _statements(text[m.end():i])))
    return out


def _statements(body):
    """[(mnemonic, [operand, ...])] for one asm body; operands lower-cased, a leading `$` dropped."""
    stmts = []
    for stmt in re.split(r"[;\n]", body):
        stmt = stmt.strip()
        if not stmt or stmt.endswith(":"):  # empty, or a label
            continue
        parts = stmt.split(None, 1)
        ops = [o.strip().lstrip("$").lower() for o in parts[1].split(",")] if len(parts) > 1 else []
        stmts.append((parts[0], [o for o in ops if o]))
    return stmts


def asm_function_statements(text):
    """(line_no, [(mnemonic, [operand, ...])]) for every CodeWarrior asm function definition,
    `asm f32 f(Vec *a, Vec *b) { ... }`, in comment-stripped text; a prototype has no body and is skipped."""
    out = []
    for m in ASM_FUNC.finditer(text):
        i, depth = m.end(), 1
        while i < len(text) and depth:
            depth += {"(": 1, ")": -1}.get(text[i], 0)
            i += 1
        while i < len(text) and text[i].isspace():
            i += 1
        end = _body_end(text, i) if i < len(text) and text[i] == "{" else -1
        if end >= 0:
            out.append((line_at(text, m.start()), _statements(text[i + 1:end])))
    return out


def vu0_float_return(stmts):
    """True for an asm function body that is a VU0 macro-mode sequence returning a float
    (remediation 33, stretch-panic-usa run 2026-09-30-027 F-1): COP2 instructions, scalar
    transfers and neutral statements, ending `jr ra` with the `mtc1 g, f0` in its delay slot
    that moves the result an earlier `qmfc2 g, vfN` took out of VU0. The pinned compiler keeps an
    `asm { }` block's `mtc1` ahead of the `jr` and fills the slot with a `nop` (80.0-84.0 on
    func_0012E970/E950/E920/E870, 100 as the function), so the function form is the only one
    that reaches those bytes (K1 §6 item 11). Any other asm function stays `inline-asm` (error)."""
    body = list(stmts)
    while body and body[-1][0].lower() == ".set":
        body.pop()                                   # a closing `.set reorder`
    if len(body) < 3:
        return False
    (jr, jops), (slot, sops) = body[-2], body[-1]
    if jr.lower() != "jr" or jops not in (["ra"], ["31"]) or slot.lower() != "mtc1" or sops[1:] != ["f0"]:
        return False
    scalar = scalar_transfers(body)
    rest = [(mn, ops) for i, (mn, ops) in enumerate(body[:-2]) if i not in scalar]
    return (len(body) - 1 in scalar and any(COP2_MNEMONIC.match(mn) for mn, _ in rest)
            and all(COP2_MNEMONIC.match(mn) or vu0_neutral(mn, ops) for mn, ops in rest))


def asm_blocks(text):
    """(line_no, [mnemonics]) for every `asm { ... }` block in comment-stripped text."""
    return [(ln, [mn for mn, _ in stmts]) for ln, stmts in asm_statements(text)]


def scalar_transfers(stmts):
    """Indices of the `mfc1`/`mtc1` statements of one asm block that carry a scalar
    between the FPU and VU0 through a GPR (K9 C3; remediation 22, run 018 F-3): an
    `mfc1 g, f` whose `g` a later `qmtc2 g, vfN` moves into VU0, or an `mtc1 g, f` whose
    `g` an earlier `qmfc2 g, vfN` took out of it, with nothing writing `g` in between.
    `stmts` is one block from asm_statements()."""
    paired = set()
    for i, (mn, ops) in enumerate(stmts):
        low = mn.lower()
        if len(ops) != 2 or low not in ("mfc1", "mtc1"):
            continue
        g = ops[0]
        rng, want = (range(i + 1, len(stmts)), QMTC2) if low == "mfc1" else (range(i - 1, -1, -1), QMFC2)
        for j in rng:
            mn2, ops2 = stmts[j]
            if want.match(mn2) and ops2[:1] == [g]:
                paired.add(i)
                break
            if GPR_WRITERS.match(mn2) and ops2[:1] == [g]:
                break  # g is rewritten before the transfer reads it (or after the one that set it)
    return paired


def mmi_transfers(stmts):
    """Indices of the statements of one asm block that transpose rows in GPRs on their way into
    VU0 (remediation 34, stretch-panic-usa run 2026-09-30-029 F-1: func_0012C950 and func_0012C9C0,
    100 as one block, 0.0 with the `_pextlw` intrinsics): a `pextlw`/`pextuw`/`pcpyld`/`pcpyud`
    whose result a later `qmtc2` moves into VU0, directly or through another of the four, and an
    `lq` that loads a row one of them reads. Since remediation-32 the same chain packs a vector from
    words (fate's func_00302978, 100: `lwu` x3, `dsll32`, `or`, `pcpyld`, `qmtc2`): a `dsll32`/`or`
    on the chain and an `lw`/`lwu`/`ld` that loads a word it reads. So do the `pextlb`/`pextlh` that widen a colour's four bytes
    (remediation-215). A load straight into a `qmtc2`
    stays foreign (`lqc2` is the VU0 load). Found backwards from each `qmtc2` operand; a GPR
    written again in between ends its chain. `stmts` is one block from asm_statements()."""
    to_vu0, to_mmi, keep = set(), set(), set()
    for i in range(len(stmts) - 1, -1, -1):
        mn, ops = stmts[i]
        if not ops:
            continue
        g = ops[0]
        if QMTC2.match(mn):
            to_vu0.add(g)
        elif (MMI_TRANSPOSE.match(mn) or MMI_UNPACK_BYTES.match(mn)) and len(ops) == 3:
            feeds = g in to_vu0 or g in to_mmi
            to_vu0.discard(g)
            to_mmi.discard(g)
            if feeds:
                keep.add(i)
                to_mmi.update(ops[1:])   # after the destination is retired: `pextlw t0, t1, t0` reads t0
        elif VEC_PACK.match(mn) and len(ops) == 3:
            feeds = g in to_vu0 or g in to_mmi
            to_vu0.discard(g)
            to_mmi.discard(g)
            if feeds:
                keep.add(i)
                to_mmi.update(ops[1:2] if mn.lower() == "dsll32" else ops[1:])   # dsll32's third operand is the shift
        elif WORD_LOAD.match(mn) and len(ops) == 2:
            if g in to_mmi:
                keep.add(i)
            to_vu0.discard(g)
            to_mmi.discard(g)
        elif GPR_WRITERS.match(mn):
            to_vu0.discard(g)
            to_mmi.discard(g)
    return keep


def vector_stores(stmts, into=None):
    """Indices of the statements of one asm block that take a vector's words out of VU0 or store a row on its way in
    (remediation-32): the `dsrl32`/MMI unpack of a `qmfc2` result (every register it reads on that path), its `ppach`/`ppacb` pack
    into bytes (each other operand the zero register; remediation-215) and an `sw`/`sd`/`sq`
    of a value on it — a `qmfc2` result, an unpacked word, or a transposed row a `qmtc2` also moves (`into`, mmi_transfers):
    fate's func_00302978 (`qmfc2`, `dsrl32`, `pcpyud`, three `sw`) and stretch-panic's func_0012CA90 (the rows of the
    sceVu0InversMatrix transpose stored with `sq`), both 100 as one block. Found forwards; a GPR written again ends its value."""
    into = mmi_transfers(stmts) if into is None else into
    vec, keep = set(), set()
    for i, (mn, ops) in enumerate(stmts):
        if not ops:
            continue
        g = ops[0]
        if WORD_STORE.match(mn) and len(ops) == 2:
            if g in vec:
                keep.add(i)
        elif QMTC2.match(mn) or mn.lower().startswith(("ctc2", "sqc2", "lqc2")):
            continue                                   # reads its GPR (or moves a vf register): writes no GPR
        elif QMFC2.match(mn):
            vec.add(g)
        elif i in into and MMI_TRANSPOSE.match(mn):
            vec.add(g)
        elif MMI_PACK_BYTES.match(mn) and len(ops) == 3 and any(o in vec for o in ops[1:]) \
                and all(o in vec or ZERO_REG.match(o) for o in ops[1:]):
            keep.add(i)
            vec.add(g)
        elif VEC_UNPACK.match(mn) and len(ops) == 3 and all(o in vec for o in ops[1:] if not re.fullmatch(r"(?:0x)?[0-9a-f]+", o)):
            keep.add(i)
            vec.add(g)
        else:
            vec.discard(g)
    return keep


def word_copies(stmts):
    """Indices of the load/store pairs of one asm block that copy a word through one GPR and nothing else (remediation-32,
    stretch-panic run 2026-10-17-039 F-2: func_0012CA90's `lw t0, 0x40(m)` / `sw t0, 0x40(out)` ahead of the VU0 code, 100 in
    the block, 99.66 with the copy in C, where the compiler picks v1): a load followed at once by the store of the same width
    and register, whose register the block reads nowhere else before writing it again."""
    keep = set()
    for i in range(len(stmts) - 1):
        (m1, o1), (m2, o2) = stmts[i], stmts[i + 1]
        if len(o1) != 2 or len(o2) != 2 or LOAD_STORE.get(m1.lower()) != m2.lower() or o1[0] != o2[0]:
            continue
        g, clean = o1[0], True
        for mn, ops in stmts[i + 2:]:
            reads = any(o == g or o.endswith(f"({g})") for o in ops[1:]) or (
                ops[:1] == [g] and (WORD_STORE.match(mn) or QMTC2.match(mn) or mn.lower().startswith("ctc2")))
            if reads:
                clean = False
                break
            if ops[:1] == [g]:
                break                                  # written again: the copy's value is dead
        if clean:
            keep.update((i, i + 1))
    return keep


@functools.lru_cache(maxsize=8)
def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", lambda m: re.sub(r"[^\n]", " ", m.group(0)), text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


# --- member-offset (remediation 19, fate run 2026-09-23-016 F-1) --------------------
# A struct member whose name states its offset (`unk_1EC`, `unk1EC`, `pad_1E8`) and whose
# declared position puts it somewhere else is C that tells the reader a wrong layout, and
# it is how a high-scoring wrong layout survives: objdiff scores instruction shape, so a
# member one word off still reads as a near-miss. func_001A04B0's parked runner attempt
# (98.4 after 76 attempts) declared unk1E0, unk1E4, unk1EC, unk1F4 back to back, so
# unk1EC sat at 0x1E8 and unk1F4 at 0x1EC; the same statements over a struct with its
# members at their named offsets matched on the first try. The layout below is
# CodeWarrior's for the EE (K1 §1): natural alignment, 16 for the 128-bit types. A struct
# holding anything it cannot size (an unknown type, a bitfield, a nested anonymous
# aggregate) is skipped whole, so the rule reports only what it can prove.
SCALAR_LAYOUT = {
    "char": 1, "signed char": 1, "unsigned char": 1, "s8": 1, "u8": 1, "bool": 1, "_Bool": 1,
    "short": 2, "unsigned short": 2, "signed short": 2, "s16": 2, "u16": 2,
    "int": 4, "unsigned": 4, "unsigned int": 4, "signed int": 4, "signed": 4, "long": 4,
    "unsigned long": 4, "s32": 4, "u32": 4, "f32": 4, "float": 4, "size_t": 4,
    "long long": 8, "unsigned long long": 8, "s64": 8, "u64": 8, "double": 8, "f64": 8,
    "u128": 16, "s128": 16, "__int128": 16, "unsigned __int128": 16,
}
# ee-gcc's: a `long` is 8 bytes under every build from 2.9-ee-990721 to 3.2, and the other types are CodeWarrior's
GCC_SCALAR_LAYOUT = dict(SCALAR_LAYOUT, **{"long": 8, "unsigned long": 8})


# --- what a declaration says beside its type and its name ---------------------------
# `extern s32 D_x SDATA;` places D_x in the small-data section through a macro of include/common.h. The word is no part of the type
# and it is not the name, wherever it stands: before the type, before the name or after it.
ATTRIBUTE = r"(?:__attribute__|__attribute)\s*\(\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)\)|__declspec\s*\([^()]*\)"
STRING_OR_CHAR = r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\''
OBJECT_MACRO = re.compile(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)(?:[ \t]+([^\n]*?))?[ \t]*$", re.M)
DECLARATION_WORDS = {"extern", "static", "const", "volatile", "register", "inline", "__inline"}


def decorations(texts):
    """The macros of `texts` that stand for an attribute and nothing else in every definition that is not empty."""
    bodies = {}
    for t in texts:
        for name, body in OBJECT_MACRO.findall(strip_comments(t)):
            bodies.setdefault(name, set()).add(body)
    return {n for n, bs in bodies.items() if any(bs) and all(re.fullmatch(rf"(?:\s*(?:{ATTRIBUTE}))*\s*", b) for b in bs)}


def undecorated(text, names=()):
    """`text` with its attributes, and the macros `names` that stand for one, blanked: every other character keeps its place."""
    words = "".join(rf"|\b{re.escape(n)}\b" for n in sorted(names))
    return re.sub(rf"({STRING_OR_CHAR})|\b(?:{ATTRIBUTE}){words}",
                  lambda m: m.group(0) if m.group(1) else re.sub(r"[^\n]", " ", m.group(0)), text)


def data_name(decl):
    """The object a declaration without parentheses declares (`extern s32 D_x[4];`), or None. A reader that has no header at hand
    knows a decoration by its place: with a type and a name accounted for, a further word in capitals is one."""
    head = re.sub(r"\b(?:struct|union|enum|class)\s+[A-Za-z_]\w*", " int ", undecorated(decl).split("=", 1)[0].rsplit("}", 1)[-1].split(";", 1)[0])
    words = [w for w in re.findall(r"[A-Za-z_]\w*", re.sub(r"\[[^\]]*\]", " ", head)) if w not in DECLARATION_WORDS]
    basic = [i for i, w in enumerate(words) if w in SCALAR_LAYOUT or w == "void"]
    words = words[basic[-1] + 1:] if basic else words
    while len(words) > (1 if basic else 2):
        caps = [i for i, w in enumerate(words) if re.fullmatch(r"[A-Z][A-Z0-9_]*", w)]
        if not caps:
            break
        del words[0 if caps[0] == 0 and not basic else caps[-1]]
    return words[-1] if words else None


OFFSET_NAME = re.compile(r"^_?unk_?(?:0x)?([0-9A-Fa-f]+)$")
AGGREGATE = re.compile(r"\b(typedef\s+)?(struct|union)\s*(\w+)?\s*\{")


BRACE = re.compile(r"[{}]")


def _body_end(text, i):
    depth = 0
    for m in BRACE.finditer(text, i):
        depth += 1 if m.group() == "{" else -1
        if depth == 0 and m.group() == "}":
            return m.start()
    return -1


@functools.lru_cache(maxsize=8)
def _newlines(text):
    return [m.start() for m in re.finditer("\n", text)]


def line_at(text, pos):
    """The number of the line that holds the offset `pos`. Counting from the head of the file for each finding took a quarter of the
    lint's time on a tree of 750 long files."""
    return bisect.bisect_left(_newlines(text), pos if pos >= 0 else len(text) + pos) + 1


def _const(expr):
    """An array dimension: a decimal or hex literal, or + - * / of them in parentheses
    (`[0x540 - 0x1F8]`). Anything else (a macro, sizeof) is None: not sized here."""
    if not re.fullmatch(r"[\s0-9A-Fa-fxX()+\-*/]+", expr):
        return None
    try:
        v = eval(re.sub(r"\b0[xX]([0-9A-Fa-f]+)|\b(\d+)\b",
                        lambda m: str(int(m.group(1), 16)) if m.group(1) else m.group(2), expr).replace("/", "//"),
                 {"__builtins__": {}}, {})
    except Exception:
        return None
    return v if isinstance(v, int) and v >= 0 else None


def _dims(s):
    n = 1
    for d in re.findall(r"\[([^\]]*)\]", s):
        v = _const(d.strip())
        if v is None:
            return None
        n *= v
    return n


def struct_layouts(text, gcc=False):
    """{name: (size, align)} for every aggregate in `text` it can size, plus a list of
    (struct name, line, [(member, offset)]) for the structs, in order of appearance."""
    known = dict((k, (v, v)) for k, v in (GCC_SCALAR_LAYOUT if gcc else SCALAR_LAYOUT).items())
    for m in re.finditer(r"\btypedef\s+([A-Za-z_][\w ]*?)\s+(\w+)\s*;", text):
        base = " ".join(m.group(1).split())
        if base in known:
            known[m.group(2)] = known[base]
    structs = []
    for m in AGGREGATE.finditer(text):
        end = _body_end(text, m.end() - 1)
        if end < 0:
            continue
        body = text[m.end():end]
        tail = re.match(r"\s*(\w+)?\s*;", text[end + 1:])
        names = [n for n in (m.group(3), tail.group(1) if (tail and m.group(1)) else None) if n]
        if "{" in body or ":" in re.sub(r"::", "", body):
            continue  # nested aggregate or bitfield: not sized here
        members, off, align, ok = [], 0, 1, True
        for decl in body.split(";"):
            decl = " ".join(decl.split())
            if not decl:
                continue
            fp = re.match(r"^[\w\s\*]+\(\s*\*\s*(\w+)\s*\)\s*\(.*\)(\s*\[.*\])?$", decl)
            if fp:
                items = [(fp.group(1), (4, 4), _dims(fp.group(2) or ""))]
            else:
                items = []
                parts = [p.strip() for p in decl.split(",")]
                hm = re.match(r"^(.*[^\w])(\w+)\s*((?:\[[^\]]*\]\s*)*)$", parts[0])
                if not hm:
                    ok = False
                    break
                base_raw = hm.group(1)
                stars0 = base_raw.count("*")
                base = " ".join(w for w in base_raw.replace("*", " ").split() if w not in ("const", "volatile", "struct", "union"))
                decls = [(stars0, hm.group(2), hm.group(3))]
                for p in parts[1:]:
                    pm = re.match(r"^(\**)\s*(\w+)\s*((?:\[[^\]]*\]\s*)*)$", p)
                    if not pm:
                        ok = False
                        break
                    decls.append((len(pm.group(1)), pm.group(2), pm.group(3)))
                for stars, nm, dims in decls:
                    if stars:
                        lay = (4, 4)
                    elif base.startswith("enum "):
                        lay = (4, 4)
                    elif base in known:
                        lay = known[base]
                    else:
                        ok = False
                        break
                    items.append((nm, lay, _dims(dims)))
            if not ok:
                break
            for name, (sz, al), n in items:
                if n is None:
                    ok = False
                    break
                off = (off + al - 1) // al * al
                members.append((name, off))
                off += sz * n
                align = max(align, al)
            if not ok:
                break
        if not ok or not members:
            continue
        if m.group(2) == "union":
            continue  # a union's members all sit at 0: nothing to check, and not sized here
        size = (off + align - 1) // align * align
        for n in names:
            known[n] = (size, align)
            known["struct " + n] = (size, align)
        structs.append((names[-1] if names else "<anonymous>", line_at(text, m.start()), members))
    return known, structs


def member_offset_findings(text, path="", gcc=False):
    out = []
    _, structs = struct_layouts(strip_comments(text), gcc)
    for sname, line, members in structs:
        for name, off in members:
            mm = OFFSET_NAME.match(name)
            if mm and int(mm.group(1), 16) != off:
                out.append({"path": path, "line": line, "rule": "member-offset", "severity": "error",
                            "source": f"struct {sname}: {name} is at 0x{off:X}, its name says 0x{int(mm.group(1), 16):X}"})
    return out


def _strip_parens(text):
    """File-scope text with every parenthesised group emptied, so a prototype's parameter
    names do not read as file-scope declarations."""
    prev = None
    while prev != text:
        prev, text = text, re.sub(r"\([^()]*\)", "()", text)
    return text


# byte-offset, the escape spelling (remediation 2026-10-15-remediation-20; Stretch Panic's `void *func_00122480(char *p)
# { return p + 0x10; }` passed every rule): a byte pointer plus or minus a constant that leaves the expression whole —
# returned, assigned to another name, or passed as an argument — is a member's address spelled as bytes. A pointer the
# function subscripts (`p[i]`) is a buffer, and `p = p + 1` steps a cursor: neither is reported.
BYTE_ESCAPE = re.compile(r"(?:\breturn\s+|(?:\b(?P<lhs>[A-Za-z_]\w*)\s*)?(?<![=!<>+\-*/%&|^])=\s*|[(,]\s*)\(?\s*(?P<name>[A-Za-z_]\w*)\s*[+-]\s*"
                         r"(?P<k>0[xX][0-9A-Fa-f]+|[1-9]\d*)\s*\)?\s*(?=[;,)])")


def byte_pointer_findings(stripped, path=""):
    """byte-offset, the declaration spelling: `(T *)(p + N)` where `p` is declared a byte
    pointer in the enclosing function (parameters and locals) or at file scope; and the escape
    spelling, `return p + N;` / `q = p + N;` / `f(p + N)`."""
    lines = stripped.splitlines()
    scope = {}
    buffers = {}
    for _name, a, b in function_spans(stripped):
        body = "\n".join(lines[a - 1:b])
        names = set(BYTE_DECL.findall(body))
        subscripted = {n for n in names if re.search(r"\b" + re.escape(n) + r"\s*\[", body)}
        for ln in range(a, b + 1):
            scope[ln] = names
            buffers[ln] = subscripted
    file_names = set(BYTE_DECL.findall(_strip_parens("\n".join(l for i, l in enumerate(lines, 1) if i not in scope))))
    out = []
    for lineno, line in enumerate(lines, 1):
        names = file_names | scope.get(lineno, set())
        hit = False
        for m in BYTE_PTR_USE.finditer(line) if names else ():
            if m.group(1) not in BYTE_CASTS and m.group(2) in names:
                out.append({"path": path, "line": lineno, "rule": "byte-offset", "severity": "error",
                            "source": f"{line.strip()}  [{m.group(2)} is declared a byte pointer]"})
                hit = True
                break
        if hit or lineno not in scope:
            continue
        for m in BYTE_ESCAPE.finditer(line) if names else ():
            nm = m.group("name")
            if nm in names and nm not in buffers.get(lineno, set()) and m.group("lhs") != nm:
                out.append({"path": path, "line": lineno, "rule": "byte-offset", "severity": "error",
                            "source": f"{line.strip()}  [{nm} is a byte pointer: {nm} {m.group(0).strip()[-12:]} is a member's address "
                                      "spelled in bytes; `&o->unk_N` on the struct that holds it is the plain spelling]"})
                break
    return out


# --- comment-named-field (remediation 2026-10-15-remediation-20) ------------------------------------
# A comment above a struct that says what an offset holds ("the flag word at +0x4") while that member
# keeps its placeholder: the analysis is done and stranded in prose. Advisory: name the member through
# `ledger.py rename --kind field` with the facts the comment cites, or let the comment say less.
CITED_OFFSET = re.compile(r"\+\s*0x([0-9A-Fa-f]+)\b|\bat\s+0x([0-9A-Fa-f]+)\b|\boffset\s+0x([0-9A-Fa-f]+)\b", re.I)
SYSTEMATIC_MEMBER = re.compile(r"^(?:unk|field|f|i|v|x|vec)_?(?:0x)?([0-9A-Fa-f]+)$")


def comment_field_findings(text, path=""):
    out = []
    stripped = strip_comments(text)
    for m in AGGREGATE.finditer(stripped):
        before = text[:m.start()].rstrip()
        if before.endswith("*/"):
            start = before.rfind("/*")
            comment = before[start:] if start >= 0 else ""
        else:
            tail = []
            for ln in reversed(before.splitlines()):
                if ln.strip().startswith("//"):
                    tail.append(ln)
                else:
                    break
            comment = "\n".join(reversed(tail))
        cited = {int(next(g for g in c if g), 16) for c in CITED_OFFSET.findall(comment)}
        if not cited:
            continue
        end = _body_end(stripped, m.end() - 1)
        if end < 0:
            continue
        body_start = m.end()
        for decl in re.finditer(r"[^;{}]+;", stripped[body_start:end]):
            nm = re.search(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*;$", decl.group(0).strip())
            if not nm:
                continue
            sm = SYSTEMATIC_MEMBER.match(nm.group(1))
            if sm and int(sm.group(1), 16) in cited:
                lead = decl.group(0)[:len(decl.group(0)) - len(decl.group(0).lstrip())]      # the newlines before the member
                ln = line_at(stripped, body_start + decl.start()) + lead.count("\n")
                out.append({"path": path, "line": ln, "rule": "comment-named-field", "severity": "advisory",
                            "source": f"{nm.group(1)}: the comment above says what +0x{int(sm.group(1), 16):X} holds; name the member "
                                      "through ledger.py rename --kind field with those facts, or say less in the comment"})
    return out


def lint_text(text, path="", draft=None, gcc=False, sqrt=False):
    """`gcc`: the pin is an ee-gcc build; `sqrt`: it compiles `sqrtf` to a call, so a block of `sqrt.s` is the only form."""
    findings = []
    stripped = strip_comments(text)
    lines = stripped.splitlines()
    gnu = gnu_asm_statements(stripped) if gcc else []
    gnu_lines = {ln for ln, _end, _stmts in gnu}
    apart = {here[0] for before, here in zip(gnu, gnu[1:])
             if [mn.lower() for mn, _ in here[2]] == ["mtc1"] and here[0] - before[1] <= 2
             and before[2] and all(COP2_MNEMONIC.match(mn) or vu0_neutral(mn, ops) for mn, ops in before[2])
             and vu0_move_apart(stripped, before[:2], here[:2])}
    for lineno, stmts in asm_statements(stripped) + [(ln, stmts) for ln, _end, stmts in gnu]:
        mnemonics = [mn for mn, _ in stmts]
        src = lines[lineno - 1].strip() if lineno <= len(lines) else "asm {"
        into = mmi_transfers(stmts)
        scalar = scalar_transfers(stmts) | into | vector_stores(stmts, into) | word_copies(stmts)
        foreign = [mn for i, (mn, ops) in enumerate(stmts)
                   if not COP2_MNEMONIC.match(mn) and i not in scalar and not vu0_neutral(mn, ops)]
        foreign_fpu = [mn for mn, ops in stmts if not (fpu_statement(mn) or vu0_neutral(mn, ops) or sqrt and COP1_SQRT.match(mn))]
        if mnemonics and not foreign and any(COP2_MNEMONIC.match(x) for x in mnemonics):
            findings.append({"path": path, "line": lineno, "rule": "vu0-asm", "severity": "advisory",
                             "source": f"{src}  [{', '.join(mnemonics)}]"})
        elif mnemonics and not foreign_fpu and any(COP1_MINMAX.match(x) or (COP1_CONV_ONLY.match(x) and not gcc)
                                                     or (sqrt and COP1_SQRT.match(x)) for x in mnemonics):
            # a float-to-int conversion block: no C spelling reaches the inline
            # 0x46000024 under the pinned 2.x build (K9 C12, remediation 17); or a min.s/max.s clamp (remediation-193);
            # or sqrt.s on a 2.x pin
            findings.append({"path": path, "line": lineno, "rule": "fpu-asm", "severity": "advisory",
                             "source": f"{src}  [{', '.join(mnemonics)}]"})
        elif lineno in gnu_lines and (fpu_only(stmts) or lineno in apart):
            findings.append({"path": path, "line": lineno, "rule": "fpu-asm", "severity": "advisory",
                             "source": f"{src}  [{', '.join(mnemonics)}]"})
        elif mnemonics and all(KERNEL_MNEMONIC.match(x) for x in mnemonics):
            # the SDK's ExitHandler() / EI() / DI(): no C spelling (remediation 28)
            findings.append({"path": path, "line": lineno, "rule": "kernel-asm", "severity": "advisory",
                             "source": f"{src}  [{', '.join(mnemonics)}]"})
        else:
            hint = ""
            if any(x.lower() in ("mfc1", "mtc1") for x in foreign) and any(COP2_MNEMONIC.match(x) for x in mnemonics):
                hint = ("; an mfc1/mtc1 is part of a VU0 block only as the scalar transfer whose GPR a qmtc2/qmfc2"
                        " in the same block moves (K9 C3)")
            elif any(MMI_TRANSPOSE.match(x) or MMI_UNPACK_BYTES.match(x) or MMI_PACK_BYTES.match(x) or x.lower() in ("lq", "sq")
                     for x in foreign) and any(COP2_MNEMONIC.match(x) for x in mnemonics):
                hint = ("; pextlw/pextuw/pcpyld/pcpyud, pextlb/pextlh and ppach/ppacb, the loads and dsll32/or they read, and the"
                        " sw/sd/sq of their rows are part of a VU0 block only on the path of a qmtc2/qmfc2 in the same block (K1 §6 item 12)")
            elif gcc and any(COP1_CONV_ONLY.match(x) for x in mnemonics):
                hint = "; ee-gcc compiles the plain cast inline: write (s32)f or (f32)n"
            elif not gcc and any(COP1_SQRT.match(x) for x in mnemonics):
                hint = "; a 3.x build compiles sqrtf(x) inline: write the call"
            findings.append({"path": path, "line": lineno, "rule": "inline-asm", "severity": "error",
                             "source": f"{src}  [not COP2: {', '.join(foreign) or 'empty block'}{hint}]"})
    vu0_fn = {ln: stmts for ln, stmts in asm_function_statements(stripped) if vu0_float_return(stmts)}
    macro_lines = {n for m in MACRO.finditer(stripped) for n in range(line_at(stripped, m.start()), line_at(stripped, m.end()) + 1)}
    for lineno, line in enumerate(lines, 1):
        if not line.strip():
            continue                                        # no rule reads a blank line, which every comment is by now
        if ASM_FUNC.search(line) and lineno in vu0_fn:
            # the VU0 float return: the one asm function that reaches its bytes (K1 §6 item 11, remediation 33)
            findings.append({"path": path, "line": lineno, "rule": "vu0-asm", "severity": "advisory",
                             "source": f"{line.strip()}  [asm function, VU0 float return: {', '.join(mn for mn, _ in vu0_fn[lineno])}]"})
        elif ASM_FUNC.search(line):
            findings.append({"path": path, "line": lineno, "rule": "inline-asm", "severity": "error", "source": line.strip()})
        hits = [(rule, sev) for rule, sev, rx in RULES if rx.search(line)]
        if lineno in gnu_lines:      # judged above by its template
            hits = [h for h in hits if h[0] != "inline-asm"]
        if ("reinterpret-lvalue", "error") in hits:  # `*(T *)&x[0]` is one finding, not two
            hits = [h for h in hits if h[0] != "overlay-cast"]
        if ("do-while-zero", "error") in hits and lineno in macro_lines:      # how a macro of several statements is written
            hits = [h for h in hits if h[0] != "do-while-zero"]
        for rule, sev in dict.fromkeys(hits):  # one finding per rule and line (register-name has two patterns)
            findings.append({"path": path, "line": lineno, "rule": rule, "severity": sev, "source": line.strip()})
    cast_spelled = {f["line"] for f in findings if f["rule"] == "byte-offset"}
    findings.extend(f for f in byte_pointer_findings(stripped, path) if f["line"] not in cast_spelled)
    if not str(path).endswith("types.h"):
        for m in TYPEDEF_REDECLARE.finditer(stripped):
            findings.append({"path": path, "line": line_at(stripped, m.start()), "rule": "typedef-redeclare",
                             "severity": "error", "source": f"{m.group(0).strip()}  [use include/types.h]"})
    defined = {m.group(1) for m in FUNC_DEF.finditer(stripped)} - NOT_FUNCS
    for m in EXTERN_FUNC.finditer(stripped):
        if m.group(1) in defined:
            findings.append({"path": path, "line": line_at(stripped, m.start()), "rule": "self-extern",
                             "severity": "advisory", "source": f"extern declaration of {m.group(1)}, which this file defines"})
    # one data object declared twice, spelled differently (`extern int D_x[];` beside `extern s32 D_x[];`): one declaration
    # per object (remediation 2026-10-15-remediation-19, fate run 031 F-5 and NEW-8)
    first = {}
    for m in EXTERN_DATA.finditer(undecorated(stripped)):
        decl, ln = " ".join(stripped[m.start():m.end()].split()), line_at(stripped, m.start())
        name = data_name(m.group(0))
        if name in first and first[name][1] != decl:
            findings.append({"path": path, "line": ln, "rule": "extern-redeclare", "severity": "advisory",
                             "source": f"{decl}  [line {first[name][0]} declares it as {first[name][1]}]"})
        first.setdefault(name, (ln, decl))
    for m in COMMENT.finditer(text):
        pm = PROCESS_COMMENT.search(m.group(0))
        if pm:
            ln = line_at(text, m.start() + pm.start())
            findings.append({"path": path, "line": ln, "rule": "process-comment", "severity": "error",
                             "source": " ".join(m.group(0).split())[:100] + "  [a comment says what the code does, not how it was matched]"})
    for m in COMMENT.finditer(text):
        ph = PLACEHOLDER.search(m.group(0))
        if ph:
            findings.append({"path": path, "line": line_at(text, m.start() + ph.start()), "rule": "placeholder-left", "severity": "error",
                             "source": " ".join(m.group(0).split())[:100] + "  [a placeholder left in accepted source]"})
    for m in M2C_PLACEHOLDER.finditer(stripped):
        findings.append({"path": path, "line": line_at(stripped, m.start()), "rule": "placeholder-left", "severity": "error",
                         "source": f"{m.group(0)}  [an m2c placeholder: write what the instructions do]"})
    findings.extend(trace_findings(text, stripped, path, draft))
    findings.extend(member_offset_findings(text, path, gcc))
    findings.extend(float_bits_findings(stripped, path))
    findings.extend(comment_field_findings(text, path))
    findings.extend(readability_debt(text, path, gcc)[0])
    if any(f["rule"] in ("vu0-asm", "fpu-asm", "kernel-asm", "inline-asm") for f in findings):
        # an asm block's operands are `register` locals by necessity (the VU0 exception,
        # K9 C3): register-local says nothing new there
        findings = [f for f in findings if f["rule"] != "register-local"]
    findings.sort(key=lambda f: (f["line"], f["rule"]))
    return findings


# --- readability debt (round 26, WP8) ---------------------------------------------------
FAKE_MARK = re.compile(r"//[ \t]*!FAKE:?[ \t]*([^\n]*)")
MOVE_MNEMONIC = re.compile(r"^(?:move|nop|or|addu|daddu|dmove)$", re.I)


@functools.lru_cache(maxsize=8)
def function_spans(stripped):
    """[(name, start_line, end_line)] for every function definition in comment-stripped text."""
    spans = []
    for m in FUNC_DEF.finditer(stripped):
        if m.group(1) in NOT_FUNCS:
            continue
        end = _body_end(stripped, m.end() - 1)
        spans.append((m.group(1), line_at(stripped, m.start()), line_at(stripped, end)))
    return spans


def _function_at(spans, line):
    for name, a, b in spans:
        if a <= line <= b:
            return name
    return None


def readability_debt(text, path="", gcc=False):
    """(findings, pinned, fake): the register-pin / fake-body findings for one file and the
    names of the functions they sit in."""
    stripped = strip_comments(text)
    spans = function_spans(stripped)
    lines = stripped.splitlines()
    pins = {}
    for lineno, line in enumerate(lines, 1):
        if re.match(r"^\s*register\b", line):
            fn = _function_at(spans, lineno)
            if fn:
                pins.setdefault(fn, []).append(lineno)
    necessary = set()          # functions whose `register` locals feed a VU0 / FPU block (K9 C3, C12)
    for lineno, stmts in asm_statements(stripped) + [(ln, st) for ln, _end, st in (gnu_asm_statements(stripped) if gcc else [])]:
        mnemonics = [mn for mn, _ in stmts]
        fn = _function_at(spans, lineno)
        if mnemonics and all(MOVE_MNEMONIC.match(mn) for mn in mnemonics):
            if fn:
                pins.setdefault(fn, []).append(lineno)
        elif mnemonics and all(COP2_MNEMONIC.match(mn) or fpu_statement(mn) or vu0_neutral(mn, ops)
                               for mn, ops in stmts):
            if fn:
                necessary.add(fn)
    for fn in necessary:
        pins.pop(fn, None)
    findings = []
    for name, a, _b in spans:
        if name in pins:
            findings.append({"path": path, "line": a, "rule": "register-pin", "severity": "advisory",
                             "source": f"{name}: register pin at line(s) {', '.join(map(str, pins[name]))}"})
    fake = []
    for m in FAKE_MARK.finditer(text):
        ln = line_at(text, m.start())
        # the marker sits above the function (its line is before the definition) or inside it
        fn = _function_at(spans, ln) or next((n for n, a, _b in spans if a > ln), None)
        why = m.group(1).strip()
        if not why:
            findings.append({"path": path, "line": ln, "rule": "fake-body-unexplained", "severity": "error",
                             "source": "// !FAKE: without a reason — say what a programmer would have written"})
        else:
            findings.append({"path": path, "line": ln, "rule": "fake-body", "severity": "advisory",
                             "source": f"{fn or '?'}: !FAKE: {why[:80]}"})
        if fn:
            fake.append(fn)
    return findings, sorted(pins), sorted(set(fake))


def draft_beside(p):
    """The draft a wip attempt was written from (wip/<fn>/draft.c, else m2c.c), or None: an accepted unit has none beside it."""
    p = Path(p)
    for name in ("draft.c", "m2c.c"):
        d = p.parent / name
        if d.is_file() and d.resolve() != p.resolve():
            return d.read_text(encoding="utf-8", errors="replace")
    return None


def trace_findings(text, stripped, path, draft):
    """trace-leftover: a printf-family call beyond the count in the function's draft; nothing without a draft."""
    if draft is None:
        return []
    want = len(TRACE_CALL.findall(strip_comments(draft)))
    hits = list(TRACE_CALL.finditer(stripped))
    return [{"path": path, "line": line_at(stripped, m.start()), "rule": "trace-leftover", "severity": "error",
             "source": f"{m.group(0)}  [a debug print the draft does not have]"} for m in hits[want:]]


# float-bits (advisory): a member assigned a 32-bit constant that is a short decimal's IEEE single (0x3F800000 is 1.0f), m2c's
# rendering of a float store into a member it typed as an integer (stretch-panic run 2026-10-20-046 F-2: 8 lane functions stored
# 0x3F800000, 0x42740000, 0x3D800000 into s32 members; the member typed f32 and `61.0f` written, the same bytes)
FLOAT_BITS = re.compile(r"(?:->|\.)\s*[A-Za-z_]\w*\s*(?:\[[^\]]*\]\s*)*=\s*(0[xX][0-9A-Fa-f]{7,8})\s*;")


def float_bits_value(v):
    """The decimal of at most four significant digits whose IEEE single has the bits `v` (0x3F800000 -> '1'), or None: a NaN or
    infinity, a magnitude outside 1e-6..1e6, a single set bit (a flag) or a value no short decimal reproduces is no float."""
    if v <= 0 or v & (v - 1) == 0:
        return None
    f = struct.unpack("<f", struct.pack("<I", v))[0]
    if f != f or f in (float("inf"), float("-inf")) or not (1e-6 <= abs(f) <= 1e6):
        return None
    for digits in range(1, 5):
        s = f"{f:.{digits}g}"
        try:
            if struct.unpack("<I", struct.pack("<f", float(s)))[0] == v:
                return s
        except (OverflowError, ValueError):
            return None
    return None


def float_bits_findings(stripped, path=""):
    out = []
    for m in FLOAT_BITS.finditer(stripped):
        s = float_bits_value(int(m.group(1), 16))
        if s is not None:
            out.append({"path": path, "line": line_at(stripped, m.start()), "rule": "float-bits", "severity": "advisory",
                        "source": f"{' '.join(m.group(0).split())}  [{m.group(1)} is the float {s}f: an f32 member, or a union of both views]"})
    return out


def moved_record(repo, name, member=None, alive=(), texts=None):
    """The command that checks a name again after its type moved, from the record of a namesake (`Obj_00210CB0@unit_0015B6A0.callback`
    for `Obj_00210CB0.callback`, or the reverse), or "". A record's key carries the unit while two units declare the type, so it
    no longer fits once the type has moved to a header or its namesake has gone (fate run 2026-12-19-073 F-3). A member whose type was
    merged into one of another name has its record under a type that is gone: that record counts when a function it cites stands in
    a file that names the kept type (`alive`: the type names declared now, `texts`: the files; fate run 2026-12-19-076 F-1). The facts are
    checked again on the tree as it is: a namesake's record alone clears nothing."""
    want, best, merged = name.split("@")[0] + (f".{member}" if member else ""), None, None
    kept = re.compile(rf"\b{re.escape(name.split('@')[0])}\b")

    def uses_kept(row):
        fns = [c["function"] for c in row["cites"] if isinstance(c, dict) and c.get("function")]
        return any(re.search(rf"\b{re.escape(fn)}\s*\(", text) for text in (texts or {}).values() if kept.search(text) for fn in fns)
    p = Path(repo) / "ledger" / "renames.jsonl"
    for line in p.read_text(encoding="utf-8").splitlines() if p.is_file() else []:
        try:
            r = json.loads(line)
        except ValueError:
            continue
        new = str(r.get("new") or "")
        if r.get("kind") != ("field" if member else "type") or r.get("op") not in ("rename", "cite") or not (r.get("check") or {}).get("ok") \
                or not r.get("cites"):
            continue
        bare = re.sub(r"@\w+", "", new)
        if bare == want:
            best = r
        elif member and alive and bare.endswith(f".{member}") and bare.split(".")[0] not in alive and uses_kept(r):
            merged = r
    best = best or merged
    if best is None:
        return ""
    cites = " ".join("--cite '" + json.dumps(c, sort_keys=True) + "'" for c in best["cites"])
    return (f". {best['new']} has a checked record from before the type moved: `ledger.py cite {name}{'.' + member if member else ''} "
            f"--kind {best['kind']} --evidence \"{best.get('evidence') or best.get('rule') or 'the same fact'}\" {cites}` checks its facts again")


def checked_type_names(repo):
    """({types}, {Type.member}) a name pass checked: the verified rows of ledger/types.jsonl (the registry) and every rename or
    cite row of ledger/renames.jsonl whose check passed (the registry is regenerated after a rename; both are read, so a name
    written a moment ago counts too)."""
    types, fields = set(), set()
    p = Path(repo) / "ledger" / "types.jsonl"
    for line in p.read_text(encoding="utf-8").splitlines() if p.is_file() else []:
        try:
            t = json.loads(line)
        except ValueError:
            continue
        if t.get("kind") == "global":
            continue
        if (t.get("evidence") or {}).get("verified"):
            types.update({t.get("name"), t.get("id")})
        for f in t.get("fields") or []:
            if (f.get("evidence") or {}).get("verified"):
                fields.update({f"{t.get('name')}.{f.get('name')}", f"{t.get('id')}.{f.get('name')}"})
    p = Path(repo) / "ledger" / "renames.jsonl"
    for line in p.read_text(encoding="utf-8").splitlines() if p.is_file() else []:
        try:
            r = json.loads(line)
        except ValueError:
            continue
        if r.get("op") in ("rename", "cite") and (r.get("check") or {}).get("ok") and r.get("new"):
            if r.get("kind") == "type":
                types.add(r["new"])
            elif r.get("kind") == "field":
                fields.add(r["new"])
    return types, fields


def attempt_homes(repo, rels):
    """{rel: unit stem} for the files among `rels` that are a function's attempts (`wip/<fn>/…`): the unit `ledger/units.json`
    lists the function in, else the record's. An open record may carry no unit (persona-4: none does), and its attempts were
    read with no home, so a member checked for the unit's own type was called invented (persona-4 run 2026-12-19-012 F-1)."""
    want = {}
    for rel in rels:
        parts = rel.split("/")
        if len(parts) >= 3 and parts[0] == "wip":
            want.setdefault(parts[1], []).append(rel)
    out = {}
    try:
        units = json.loads((Path(repo) / "ledger" / "units.json").read_text(encoding="utf-8")).get("units") or [] if want else []
    except (OSError, ValueError, AttributeError):
        units = []
    for u in units:
        for fn in (u.get("functions") or []) if isinstance(u, dict) and u.get("id") else []:
            for rel in want.get(fn, []):
                out.setdefault(rel, u["id"])
    p = Path(repo) / "ledger" / "functions.jsonl"
    for line in p.read_text(encoding="utf-8").splitlines() if want and p.is_file() else []:
        try:
            r = json.loads(line)
        except ValueError:
            continue
        if r.get("name") in want and r.get("unit"):
            for rel in want[r["name"]]:
                out.setdefault(rel, r["unit"])
    return out


def invented_name_findings(repo, paths):
    """invented-name (error): a type or member a file declares outside the placeholder forms (evidence_c.type_systematic and
    field_systematic over the model's layout) with no checked record. K1 §4: a type or member written at S6 or S8 keeps its
    placeholder, names come from the name pass through `ledger.py rename`, and the batch lane never names; the mark's lint had
    no rule for it, and 10 types and 5 members with invented names (Pose, Mtx, Quad5, Slot.vec …) entered stretch-panic through
    lane marks (run 2026-10-20-046 F-1). A type letter before the offset is a union's view and a name in a struct (stretch-panic
    run 2026-10-20-048 F-1). Runs where a ledger is (a workbench); the contributor copy's public tree has none.
    An attempt under `wip/<fn>/` is a draft for its function's unit: its copy of a type is checked against the record of the type
    that unit sees, and it is no second bearer of the name (fate run 2026-10-27-054 F-1: an S8 rewrite that redeclared
    Obj_001F1C20 read its checked `flags` as invented)."""
    repo = Path(repo)
    if not (repo / "ledger" / "functions.jsonl").is_file():
        return []
    if (repo / "config" / "ps2-mwcc" / "tree.json").is_file():       # an adopted tree: the other project's names stay (tree_lint.py)
        import tree_lint
        return tree_lint.names_findings(repo, paths, checked_type_names(repo))
    import cmodel
    from evidence_c import field_systematic, type_systematic
    heads, srcs = cmodel.source_paths(repo)
    items = {str(p.relative_to(repo)).replace("\\", "/"): p.read_text(encoding="utf-8", errors="replace") for p in heads + srcs}
    tree = set(items)
    rels = {}
    for p in paths:
        p = Path(p)
        rel = str(p.relative_to(repo)).replace("\\", "/") if p.is_relative_to(repo) else str(p)
        rels[rel] = p
        items.setdefault(rel, p.read_text(encoding="utf-8", errors="replace"))
    m = cmodel.load(repo, texts=items)
    types, fields = checked_type_names(repo)
    homes = attempt_homes(repo, [r for r in rels if r not in tree])
    bearers, tree_bearers = {}, {}          # how many aggregates bear a bare name: a record under a bare name clears one type only
    for x in m.aggs.values():               # (remediation-39 F-2: Dst@unit_001793C0's checked v10 cleared Dst@unit_001608D0's)
        if x.get("name"):
            bearers[x["name"]] = bearers.get(x["name"], 0) + 1
            if x.get("file") in tree:
                tree_bearers[x["name"]] = tree_bearers.get(x["name"], 0) + 1

    def seen_from(name, home):
        """The tree's id of the type `name` as the unit `home` sees it: its own copy, else the one header that bears it."""
        mine = [x for x in m.aggs.values() if x.get("name") == name and x.get("file") in tree]
        if any(Path(x["file"]).stem == home for x in mine):
            return name if tree_bearers.get(name, 0) == 1 else f"{name}@{home}"
        if sum(1 for x in mine if x["file"].startswith("include/")) == 1:
            return name
        return None

    def checked(pool, name, keyed, bare):
        return keyed in pool or (bare in pool and bearers.get(name, 0) == 1)
    out = []
    for a in m.aggs.values():
        if a.get("file") not in rels:
            continue
        name, tid = a.get("name") or "", a.get("id") or ""
        rel = a["file"]
        key = seen_from(name, homes[rel]) if rel in homes else None

        def ok(pool, keyed, bare):
            if rel in homes:                # an attempt's copy: the record of its unit's type, never a namesake's bare one
                return key is not None and key + bare[len(name):] in pool
            return checked(pool, name, keyed, bare)
        if name and "." not in name and "<" not in name and not type_systematic(tid or name) and not ok(types, tid, name):
            out.append({"path": rel, "line": a.get("line") or 1, "rule": "invented-name", "severity": "error",
                        "source": f"{a.get('kind')} {name}: a type's name comes from the name pass (`ledger.py rename` with a checked fact); "
                                  "until then its placeholder (Obj_<addr>, Obj<size>)" + (moved_record(repo, tid or name) if rel not in homes else "")})
        for mem in a.get("members") or []:
            nm = mem.get("name") or ""
            if not nm or field_systematic(nm, mem.get("offset"), mem.get("bit") if mem.get("bits") is not None else None,
                                          union=a.get("kind") == "union"):
                continue
            if ok(fields, f"{tid}.{nm}", f"{name}.{nm}"):
                continue
            out.append({"path": rel, "line": mem.get("line") or a.get("line") or 1, "rule": "invented-name", "severity": "error",
                        "source": f"{name}.{nm}: a member's name comes from the name pass; until then unk_<offset> "
                                  "(pad_<offset> for bytes no code reaches, a type letter before the offset for a union's views)"
                                  + (moved_record(repo, tid or name, nm, set(bearers), items) if rel not in homes else "")})
    out.extend(inline_helper_findings(repo, {rel: items[rel] for rel in rels}))
    return out


PROJECT_INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', re.M)


def headers_of_attempts(repo, paths):
    """The project's headers the attempts among `paths` include, at any depth, that are not among `paths` themselves: what an
    attempt declares through a header written beside it is part of what the mark accepts (persona-4 run 2026-12-24-013 F-5: a
    member named `callback` in a new include/obj_00609850.h passed the mark of 8 attempts that include it, and the same member
    written inside an attempt was refused). A file of src/ brings none: the whole-tree run lints every header by itself."""
    repo, seen, out = Path(repo).resolve(), {Path(p).resolve() for p in paths}, []
    todo = [Path(p).resolve() for p in paths if (repo / "wip") in Path(p).resolve().parents]
    while todo:
        here = todo.pop()
        for inc in PROJECT_INCLUDE.findall(here.read_text(encoding="utf-8", errors="replace")):
            h = next((c for c in (here.parent / inc, repo / "include" / inc) if c.is_file()), None)
            if h is not None and h.resolve() not in seen and (repo / "include") in h.resolve().parents:
                seen.add(h.resolve())
                out.append(h.resolve())
                todo.append(h.resolve())
    return sorted(out)


INLINE_HELPER = re.compile(r"^[ \t]*(?:static[ \t]+)?(?:__inline__|__inline|inline)\b[^;{}()]*?(?<![:\w])(\w+)[ \t]*\([^;{}]*\)\s*\{", re.M)
INLINE_PLACEHOLDER = re.compile(r"inline_[0-9A-F]{8}(?:_\d+)?")


def inline_helper_findings(repo, texts):
    """invented-name for a helper: an `inline` function a file defines at file scope has no address and no ledger record, so
    no writer can check a name for it or return one to a placeholder. It keeps `inline_<ADDR>` (the address of the first
    function that uses it; `_<n>` after it for a second helper of that function) until a name pass can cite a fact for it
    (K1 §4). A recorded function declared inline keeps its own name. stretch-panic run 2026-11-25-059 F-4: the lane wrote
    `Obj_00178990_SetUnk360` into two units, and the attempt files of the PS2 targets hold 22 such names (set_unk_1690,
    nop_stub, func_00178990_SetFlags)."""
    recorded = set()
    for ln in (Path(repo) / "ledger" / "functions.jsonl").read_text(encoding="utf-8").splitlines():
        if ln.strip():
            r = json.loads(ln)
            recorded.add(r.get("name"))
            recorded.update(x.get("name") for x in r.get("renamed_from") or [])
    out = []
    for rel, text in texts.items():
        code = strip_comments(text)
        for m in INLINE_HELPER.finditer(code):
            name = m.group(1)
            if name in recorded or INLINE_PLACEHOLDER.fullmatch(name):
                continue
            out.append({"path": rel, "line": line_at(code, m.start(1)), "rule": "invented-name", "severity": "error",
                        "source": f"inline helper {name}: a helper the source defines keeps the placeholder inline_<ADDR> (the address "
                                  "of the first function that uses it, `_<n>` for a further one) until a name pass has a checked fact for it"})
    return out


# --- call-arity and void-result (remediation 2026-11-07-remediation-105, fate run 2026-11-07-061 F-2) ----------
# A call that leaves an argument register alone compiles to the bytes of a call that passes it, and a definition typed void
# over a tail call leaves the callee's result where its callers read it, so a 100 shows neither, and an empty prototype lets
# every unit compile either way: 30 calls and 3 definitions stood in fate's reviewed source (func_00165EA0 called with one
# argument where the bytes pass three). A call is compared with the definition src/ holds of its callee; a function with
# no definition yet, a C++ unit (the compiler checks those) and a name two files define are left alone. On a file run a
# definition is also compared with the calls of the tree's other files, so an attempt that drops a parameter is reported on
# its own line. Which side is wrong is the call sites' question: what they load into the argument registers.
CALL_SHAPE_BLANKS = re.compile(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)
CALL_SHAPE_NAME = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
CALL_SHAPE_KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "do", "else", "case", "goto"}
CALL_SHAPE_DECLARATION = re.compile(r"^\s*(?:(?:extern|static|const|volatile|struct|union|enum)\s+)*[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)*[\s*]+$")
CALL_SHAPE_STATEMENT = re.compile(r"^\s*(?:return|else|case|goto|do)\b")
CALL_SHAPE_USED = re.compile(r"(?:=|\breturn|[(!,&|+\-*/<>?%^~])\s*$")


def call_shape_code(text):
    """C text with comments, string and character contents and preprocessor lines blanked; the line numbers stay, and so do a
    literal's quotes, since `f("text")` passes an argument."""
    def blank(m):
        s = m.group(0)
        return s[0] + " " * (len(s) - 2) + s[-1] if s[0] in "\"'" else re.sub(r"[^\n]", " ", s)
    blanked = CALL_SHAPE_BLANKS.sub(blank, text)
    out, more = [], False
    for ln in blanked.split("\n"):
        hit = more or ln.lstrip().startswith("#")
        more = hit and ln.rstrip().endswith("\\")
        out.append("" if hit else ln)
    return "\n".join(out)


def call_shape_close(code, i):
    """The index of the `)` that closes the `(` at i, or -1."""
    depth = 0
    for j in range(i, len(code)):
        if code[j] == "(":
            depth += 1
        elif code[j] == ")":
            depth -= 1
            if depth == 0:
                return j
    return -1


def call_shape_args(text):
    """The top-level comma-separated pieces of a parameter or argument list."""
    if not text.strip():
        return []
    out, depth, cur = [], 0, []
    for ch in text:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        if ch == "," and depth == 0:
            out.append("".join(cur))
            cur = []
        else:
            cur.append(ch)
    return out + ["".join(cur)]


# a macro call that stands alone on its line at the left margin (`SYSCALL_STUB(func_0042C2F0, 116)`): it ends no declaration, so the
# text after it is read as if the line were empty
CALL_SHAPE_MACRO = re.compile(r"^[A-Z][A-Z0-9_]*\([^()\n]*\)[ \t]*$", re.M)


def call_shape_text(code):
    """The code with each such line as spaces; the positions stay."""
    return CALL_SHAPE_MACRO.sub(lambda m: " " * len(m.group(0)), code)


def call_shape_definitions(code):
    """{name, params, variadic, void, static, line} of every function defined at brace depth 0."""
    code = call_shape_text(code)
    out, depth, start = [], 0, 0
    for i, ch in enumerate(code):
        if ch == "{":
            if depth == 0:
                m = next(iter(CALL_SHAPE_NAME.finditer(code, start, i)), None)
                head = code[start:m.start()] if m else ""
                close = call_shape_close(code, m.end() - 1) if m else -1
                if (head.strip() and "=" not in head and m.group(1) not in CALL_SHAPE_KEYWORDS and -1 < close < i
                        and not code[close + 1:i].strip()):
                    args = [a.strip() for a in call_shape_args(code[m.end():close])]
                    args = [] if args == ["void"] else args
                    out.append({"name": m.group(1), "params": sum(1 for a in args if a != "..."), "variadic": "..." in args,
                                "void": bool(re.search(r"\bvoid\s*$", head)), "static": bool(re.search(r"\bstatic\b", head)),
                                "line": line_at(code, m.start())})
            depth += 1
        elif ch == "}":
            depth = max(0, depth - 1)
            if depth == 0:
                start = i + 1
        elif ch == ";" and depth == 0:
            start = i + 1
    return out


def call_shape_calls(code, names):
    """{name, args, line, used} of every call of a name in `names`; a declaration, at file or block scope, is no call."""
    code = call_shape_text(code)
    out = []
    for m in CALL_SHAPE_NAME.finditer(code):
        name = m.group(1)
        if name not in names or (m.start() and code[m.start() - 1] in ".>"):
            continue
        k = m.start() - 1
        while k >= 0 and code[k] not in ";{}":
            k -= 1
        before = code[k + 1:m.start()]
        if CALL_SHAPE_DECLARATION.match(before) and not CALL_SHAPE_STATEMENT.match(before):
            continue
        close = call_shape_close(code, m.end() - 1)
        if close < 0:
            continue
        out.append({"name": name, "args": len(call_shape_args(code[m.end():close])), "line": line_at(code, m.start()),
                    "used": bool(CALL_SHAPE_USED.search(before))})
    return out


def call_shape_callee(defs, name, rel):
    """The one definition a call of `name` in file `rel` reaches: the file's own static, else the tree's one non-static."""
    rows = defs.get(name) or []
    mine = [d for d in rows if d["static"] and d["file"] == rel]
    rows = mine or [d for d in rows if not d["static"]]
    return rows[0] if len(rows) == 1 else None


def call_shape_wrong(call, d):
    """Why `call` disagrees with the definition `d`: (rule, the words), or None."""
    if d["void"] and call["used"]:
        return "void-result", f"its result is read, and {d['file']}:{d['line']} defines {d['name']} void"
    if call["args"] != d["params"] and not (d["variadic"] and call["args"] >= d["params"]):
        return "call-arity", (f"{call['args']} argument(s), and {d['file']}:{d['line']} defines {d['name']} with "
                              f"{d['params']}{' or more' if d['variadic'] else ''}")
    return None


ASM_ROW = re.compile(r"^\s*/\*[^*]*\*/\s+([a-z][\w.]*)\s*(.*?)\s*$")
ASM_WORD = re.compile(r"^(\s*/\*[^*]*\*/\s+)\.word\s+0x[0-9A-Fa-f]+\s*#\s*([a-z][\w.]*\s[^#\n]*?)\s*(?:#.*)?$")      # an instruction the split spells as its word


_ASM = {}          # {an assembly file: (its time and size, its text, its glabel lines)}: three checks read the split, tens of megabytes
GLABEL = re.compile(r"\nglabel (\w+)")               # a literal first, which the search skips to
JAL = re.compile(r"jal\s+(\w+)\s*$", re.M)


def asm_files(root):
    """The split assembly the lint reads: the segment files and the functions cut out of them, in path order."""
    return sorted([*root.glob("*.s"), *root.glob("nonmatchings/**/*.s")])


def asm_text(p):
    """An assembly file's text and its glabel lines [(position, name)], read once while the file stands."""
    st = p.stat()
    if _ASM.get(p, (None,))[0] != (st.st_mtime_ns, st.st_size):
        text = p.read_text(encoding="utf-8", errors="replace")
        first = re.match(r"glabel (\w+)", text)
        _ASM[p] = ((st.st_mtime_ns, st.st_size), text,
                   ([(0, first.group(1))] if first else []) + [(m.start() + 1, m.group(1)) for m in GLABEL.finditer(text)])
    return _ASM[p][1:]


def asm_calls(text):
    """[(position, callee)] of every `jal` that ends its line."""
    return [(m.start(), m.group(1)) for m in JAL.finditer(text) if not m.start() or not (text[m.start() - 1].isalnum() or text[m.start() - 1] == "_")]


def asm_row(line):
    """(mnemonic, operands) of a line of the split's assembly, or None. An instruction the assembler would encode another way stands
    there as `.word 0x46000024  # cvt.w.s $f0, $f0`, and reads and writes the registers its comment names."""
    m = ASM_ROW.match(ASM_WORD.sub(r"\1\2", line) if ".word" in line else line)
    return m.groups() if m else None
ASM_ARGS = {"$a0": 1, "$a1": 2, "$a2": 3, "$a3": 4, "$t0": 5, "$t1": 6, "$t2": 7, "$t3": 8}      # the EE passes eight integer arguments
ASM_FLOATS = {f"$f{n}": n - 11 for n in range(12, 20)}      # and eight float ones, counted apart ($f12 is the first)
ASM_STORES = {"sb", "sh", "sw", "sd", "sq", "swl", "swr", "sdl", "sdr", "swc1", "sdc1", "sqc2"}
ASM_NO_WRITE = {"div", "divu", "div1", "divu1", "mtlo", "mthi", "mtlo1", "mthi1", "jr", "jalr", "cache", "pref"}     # every operand is read


def asm_arguments(body, table=ASM_ARGS):
    """How many integer arguments (with `table` ASM_FLOATS, float arguments) a function's assembly shows it takes: the highest argument register read before anything writes it,
    on the straight way in (up to a label another path reaches, a call or an unconditional jump; a conditional branch is walked past).
    0 when it shows none, and for a variadic function, which stores its argument registers to the stack in a row."""
    written, need, homed, last = set(), 0, 0, False
    for ln in body.split("\n"):
        row = asm_row(ln)
        if not row:
            if re.match(r"^\s*(?:jlabel\s|\.?L\w+:)", ln):
                break
            continue
        mn, ops = row
        args = [x.strip() for x in ops.split(",")] if ops else []
        into = mn in ("mtc1", "dmtc1")                          # its second operand is the one written
        both = mn in ASM_STORES or mn in ASM_NO_WRITE or mn.startswith(("b", "mtc", "ctc", "qmtc", "c.")) \
            or (mn in ("mult", "multu", "mult1", "multu1") and len(args) < 3)          # with three operands the first is written
        regs = re.findall(r"\$\w+", ", ".join(args[:1] if into else args if both else args[1:]))
        if mn in ASM_STORES and args and args[0] in table and args[0] not in written and len(args) > 1 and args[1].endswith("($sp)"):
            homed += 1
            if homed > 2:
                return 0
        else:
            need = max([need] + [table[r] for r in regs if r in table and r not in written])
        if into and len(args) > 1:
            written.add(args[1])
        elif args and not both:
            written.add(args[0])
        if last:
            break
        last = mn in ("jal", "j", "jr", "jalr", "b")       # its delay slot still runs
    return need


def asm_bodies(repo, names):
    """{name: its assembly} of the functions of `names` the repository keeps as assembly (asm/, which the public tree lacks)."""
    root, out = Path(repo) / "asm", {}
    if not names or not root.is_dir():
        return out
    for p in root.glob("nonmatchings/**/*.s"):
        if p.stem in names:
            out[p.stem] = asm_text(p)[0]
    left = set(names) - set(out)
    body = re.compile(r"^glabel (\w+)\n(.*?)(?=^endlabel \1$|^glabel |\Z)", re.S | re.M)
    for p in sorted(root.glob("*.s")) if left else []:
        text, heads = asm_text(p)
        for at, name in heads:
            m = body.match(text, at) if name in left else None
            if m:
                out[name] = m.group(2)
    return out


def asm_arity_rows(repo, linted, defs):
    """[(path, line, "call-arity", text)] of the calls in `linted` ({path: code}) that pass fewer arguments than the callee's assembly reads,
    for callees src/ does not define (persona-4 run 2026-12-15-011 F-1: two lane matches at 100 dropped a parameter). The float
    argument registers count beside the integer ones (fate run 2026-12-19-073 F-1: three calls dropped an f32 argument)."""
    class Every:                         # any name is a candidate callee; the ones asm/ does not hold fall out below
        def __contains__(self, name):
            return name not in CALL_SHAPE_KEYWORDS and name not in defs
    calls = [(rel, c) for rel, code in linted.items() for c in call_shape_calls(code, Every())]
    need = {n: (asm_arguments(body), asm_arguments(body, ASM_FLOATS)) for n, body in asm_bodies(repo, {c["name"] for _rel, c in calls}).items()}

    def words(ints, floats):
        if not floats:
            return f"${list(ASM_ARGS)[ints - 1][1:]} before writing it, its argument {ints}"
        return (f"${list(ASM_FLOATS)[floats - 1][1:]} before writing it: {floats} float argument(s)"
                + (f" beside {ints} integer one(s), the last in ${list(ASM_ARGS)[ints - 1][1:]}" if ints else ""))
    return [(rel, c["line"], "call-arity", f"{c['name']}: {c['args']} argument(s), and its assembly reads {words(*need[c['name']])}")
            for rel, c in calls if c["args"] < sum(need.get(c["name"], (0, 0)))]


def asm_result_read(rows, reg):
    """Whether the assembly `rows` [(mnemonic, operands)] that follow a call read `reg` before anything writes it, on the straight way on
    (up to a label, the next call or an unconditional jump)."""
    last = False
    for mn, ops in rows:
        if mn is None:
            return False
        args = [x.strip() for x in ops.split(",")] if ops else []
        into = mn in ("mtc1", "dmtc1")
        both = mn in ASM_STORES or mn in ASM_NO_WRITE or mn.startswith(("b", "mtc", "ctc", "qmtc", "c.")) or (mn in ("mult", "multu", "mult1", "multu1") and len(args) < 3)
        if reg in re.findall(r"\$\w+", ", ".join(args[:1] if into else args if both else args[1:])):
            return True
        if (args[1:2] == [reg]) if into else (args[:1] == [reg] and not both):
            return False
        if last:
            return False
        last = mn in ("jal", "j", "jr", "jalr", "b")
    return False


def asm_result_rows(repo, linted, defs):
    """[(path, line, "void-result", text)] of the definitions in `linted` typed void whose result a caller the repository still keeps as
    assembly reads ($v0, or $f0 for a float; fate run 2026-12-19-073 F-1: two functions stood without their f32 result)."""
    void = {d["name"]: (rel, d["line"]) for rel in linted for rows in defs.values() for d in rows if d["file"] == rel and d["void"] and not d["static"]}
    root, out, seen = Path(repo) / "asm", [], set()
    if not void or not root.is_dir():
        return out
    ours = {n for rows in defs.values() for n in (d["name"] for d in rows)}
    for p in asm_files(root):
        text, heads = asm_text(p)
        for m in JAL.finditer(text):
            name = m.group(1)
            if name not in void or name in seen or m.start() and (text[m.start() - 1].isalnum() or text[m.start() - 1] == "_"):
                continue
            i = bisect.bisect_left(heads, (m.start(),)) - 1
            caller = heads[i][1] if i >= 0 else None
            if caller is None or caller in ours:        # a caller src/ defines is compared as C; its assembly may be an older split's
                continue
            rows = []
            for ln in text[m.end():m.end() + 4000].split("\n")[1:]:
                r = asm_row(ln)
                if r:
                    rows.append(r)
                elif re.match(r"^\s*(?:[jag]label\s|endlabel\s|\.?L\w+:)", ln):
                    rows.append((None, ""))
                    break
            # rows[0] is the delay slot, which runs before the callee does
            reg = next((x for x in ("$v0", "$f0") if asm_result_read(rows[1:], x)), None)
            if reg:
                seen.add(name)
                rel, line = void[name]
                out.append((rel, line, "void-result", f"{name}: defined void, and {caller}'s assembly reads {reg} after the call: it returns "
                            + ("a float" if reg == "$f0" else "a value")))
    return out


def call_shape_rows(repo, paths, whole):
    """[(path, line, rule, text)] for the C files `paths` of the repository; `whole` says they are its whole tree. A file
    outside src/ (an attempt) stands in for the tree's definitions of the functions it defines."""
    repo = Path(repo)
    tree = {}
    for p in sorted((repo / "src").rglob("*.c")) if (repo / "src").is_dir() else []:
        tree[str(p.relative_to(repo)).replace("\\", "/")] = call_shape_code(p.read_text(encoding="utf-8", errors="replace"))
    linted = {}
    for p in paths:
        p = Path(p)
        if p.suffix == ".c" and p.is_file():
            rel = str(p.relative_to(repo)).replace("\\", "/") if p.is_relative_to(repo) else str(p)
            linted[rel] = tree[rel] if rel in tree else call_shape_code(p.read_text(encoding="utf-8", errors="replace"))
    defs = {}
    for rel, code in tree.items():
        for d in call_shape_definitions(code):
            defs.setdefault(d["name"], []).append(dict(d, file=rel))
    for rel, code in linted.items():
        if rel not in tree:
            for d in call_shape_definitions(code):
                defs[d["name"]] = [dict(d, file=rel)]
    out = []
    for rel, code in linted.items():
        for call in call_shape_calls(code, defs):
            d = call_shape_callee(defs, call["name"], rel)
            wrong = call_shape_wrong(call, d) if d else None
            if wrong:
                out.append((rel, call["line"], wrong[0], f"{call['name']}: {wrong[1]}"))
    out += asm_arity_rows(repo, linted, defs) + asm_result_rows(repo, linted, defs)
    if not whole:
        mine = {d["name"]: d for rows in defs.values() for d in rows if d["file"] in linted}
        for rel, code in tree.items():
            if rel in linted:
                continue
            for call in call_shape_calls(code, mine):
                d = call_shape_callee(defs, call["name"], rel)
                wrong = call_shape_wrong(call, d) if d else None
                if wrong:
                    out.append((d["file"], d["line"], wrong[0], f"{call['name']}: {rel}:{call['line']} calls it: {wrong[1]}"))
    return list(dict.fromkeys(out))


def lint_file(p, rel=None, gcc=False, sqrt=False):
    return lint_text(p.read_text(encoding="utf-8", errors="replace"), rel or str(p), draft_beside(p), gcc, sqrt)


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0], formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("--repo")
    ap.add_argument("--target", help="a registered target (the pack's verb; reads the project's registry)")
    ap.add_argument("files", nargs="*")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args()
    if a.target:
        reg = Path(__file__).resolve().parents[3] / "targets" / "registry.json"
        hit = [t for t in (json.loads(reg.read_text(encoding="utf-8")).get("targets") or []) if t.get("slug") == a.target] if reg.is_file() else []
        if not hit:
            print(f"{a.target!r} is not a registered target", file=sys.stderr)
            return 2
        a.repo = hit[0]["live"]
    home = Path(__file__).resolve().parent.parent
    if not a.repo and (home / "src").is_dir():
        a.repo = str(home)   # the contributor copy at tools/lint_c.py lints the repository it sits in
    if not a.repo:
        print("--repo <path> or --target <slug> is required", file=sys.stderr)
        return 2
    repo = Path(a.repo).resolve()
    if not repo.is_dir():
        print(f"no such repo: {repo}", file=sys.stderr)
        return 2
    if a.files:
        paths = [Path(f) if Path(f).is_absolute() else repo / f for f in a.files]
    else:
        paths = (sorted(p for p in (repo / "src").rglob("*") if p.suffix in SOURCE_SUFFIXES and p.is_file())
                 + sorted((repo / "include").rglob("*.h")))
    findings, gcc, sqrt = [], is_gcc_repo(repo), sqrt_is_a_call(repo)
    own = len(paths)
    paths += headers_of_attempts(repo, [p for p in paths if p.is_file()]) if a.files else []
    for p in paths:
        if not p.is_file():
            print(f"not a file: {p}", file=sys.stderr)
            return 2
        rel = str(p.relative_to(repo)) if p.is_relative_to(repo) else str(p)
        findings.extend(lint_file(p, rel, gcc, sqrt))
    if (repo / "config" / "ps2-mwcc" / "tree.json").is_file():       # an adopted tree (S15)
        import tree_lint
        findings = tree_lint.settle(repo, findings)
    findings.extend(invented_name_findings(repo, paths))
    if (Path(__file__).resolve().parent / "pooled_c.py").is_file():       # they read the split's data and code; the public tree has neither
        import pooled_c
        import signature_c
        texts = {str(p.relative_to(repo)) if p.is_relative_to(repo) else str(p): p.read_text(encoding="utf-8", errors="replace") for p in paths[:own]}
        findings.extend({"path": path, "line": line, "rule": "pooled-float", "severity": "advisory", "source": text}
                        for path, line, text in pooled_c.rows(repo, texts))
        findings.extend({"path": path, "line": line, "rule": "dropped-argument", "severity": "advisory", "source": text}
                        for path, line, text in signature_c.rows(repo, texts, sys.modules[__name__]))
    # an attempt answers for the errors of a header it includes, never for its advisories, which the header's own notes carry
    theirs = {str(p.relative_to(repo)) for p in paths[own:]}
    findings = [f for f in findings if f["path"] not in theirs or f["severity"] == "error"]
    paths = paths[:own]
    for path, line, rule, text in call_shape_rows(repo, paths, not a.files):
        findings.append({"path": path, "line": line, "rule": rule, "severity": "error",
                         "source": f"{text}  [a 100 cannot show this; the registers at the call sites decide which side is wrong]"})
    errors = [f for f in findings if f["severity"] == "error"]
    for f in findings:   # the contract's finding shape beside this lint's own keys
        f.setdefault("level", "error" if f["severity"] == "error" else "advisory")
        f.setdefault("text", f["source"])
    if a.json:
        print(json.dumps({"files": len(paths), "findings": findings, "errors": len(errors)}))
    else:
        for f in findings:
            print(f"{f['path']}:{f['line']}: {f['rule']}{'' if f['severity'] == 'error' else ' (advisory)'}: {f['source']}")
        print(f"lint_c: {len(paths)} file(s), {len(errors)} error finding(s), {len(findings) - len(errors)} advisory")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
