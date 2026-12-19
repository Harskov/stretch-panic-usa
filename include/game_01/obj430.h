#ifndef GAME_01_OBJ430_H
#define GAME_01_OBJ430_H
#include "types.h"
/* The object initialised by the pair func_00151460 and func_001514A0, agreed by
   both: each sets bit 0x04000000 of the word at +0x60, stores an s32 at +0x410
   and an f32 at +0x414, and writes a discriminator byte at +0x418 (0 in
   func_00151460, 1 in func_001514A0) before filling the 16 bytes at +0x420. The
   two functions are the two variants of one initialisation on one layout. func_00151730
   passes its object to func_00151460 and writes the pair at +0x364.

   The 16 bytes at +0x420 are reached at two widths, so the field is a union:
   func_00151460 writes the four words separately (0, 0, 0, 1.0f) and
   func_001514A0 copies all sixteen at once as one 128-bit quadword (lq/sq). This is a noted conflict, not a second
   struct laid over the first.

   func_001522E0 also reads +0x410, as an f32 rather than the s32 stored here,
   and reaches +0x140 and +0x270, which no function here reaches. One shared
   offset with a conflicting type is not evidence of the same object, so that
   function keeps its own view until a caller links them. */
typedef union Quad420 {
    /* 0x00 */ u128 unk_0;
    struct {
        s32 unk_00;
        s32 unk_04;
        s32 unk_08;
        f32 unk_0C;
    /* 0x00 */ } w0;
} Quad420;

typedef struct Obj430 {
    u8 unk_00[0x60];
    u32 unk_60;
    u8 unk_64[0x300];
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ s32 unk_368;
    u8 unk_36C[0xA4];
    s32 unk_410;
    f32 unk_414;
    u8 unk_418;
    u8 unk_419[0x7];
    Quad420 unk_420;
} Obj430;
#endif
