#ifndef GAME_01_OBJ2F8_H
#define GAME_01_OBJ2F8_H
#include "common.h"
#include "obj_006A6730.h"
/* The object with a backup pair for the two words at +0x64/+0x68, agreed by
   func_0016E740 and func_0016E760: func_0016E740 copies +0x64/+0x68 into
   +0x2F8/+0x2FC and func_0016E760 copies them back, so the two functions are the
   save and restore halves of one operation on one layout.

   The same object carries a state: func_00179DF0, func_00179E80, func_00179F40,
   func_0017A3D0, func_0017A5B0, func_0017A640 and func_0017A950 each store a state
   number at +0x2B0 (0, 1, 2, 4, 5, 6, 7), a count at +0x178 and a word at +0x180,
   and clear +0x2B4..+0x2BC. func_00179F40, func_0017A3D0, func_0017A5B0,
   func_0017A640 and func_0017A950 then pass the object unchanged to func_0016E760
   (func_00179F40 then clears the word at +0x504), and func_0017B170, which stores
   a vtable at +0x00 and writes +0x64/+0x68, is the only caller of both
   func_00179DF0 and func_0016E740. The words stored at +0x180 are the bit patterns
   of 0.5, 0.75, 1.0 and 2.0, stored from integer registers, so the field stays s32.

   The Vec members are those func_0016E040, func_0016E0B0, func_0016E270, func_0016E340,
   func_0016DF60 and func_0017A5E0 pass to the vector functions; func_0017A5E0 hands its object on to
   func_0017A220, so it is this layout too. */
typedef struct Obj2F8 {
    unsigned char unk_00[0x10];
    /* 0x010 */ Quad unk_10;
    /* 0x020 */ Vec unk_20;
    /* 0x030 */ Vec unk_30;
    /* 0x040 */ Vec unk_40;
    unsigned char unk_50[0x14];
    s32 unk_64;
    s32 unk_68;
    unsigned char unk_6C[0x68];
    /* 0x0D4 */ s32 unk_D4;
    unsigned char unk_D8[4];
    /* 0x0DC */ s32 unk_DC;
    unsigned char unk_E0[0x98];
    s32 unk_178;
    unsigned char unk_17C[4];
    s32 unk_180;
    unsigned char unk_184[0xC];
    /* 0x190 */ Elem_006A6730 unk_190;
    /* 0x1E0 */ Vec unk_1E0;
    unsigned char unk_1F0[0x50];
    /* 0x240 */ Vec unk_240;
    /* 0x250 */ Vec unk_250;
    unsigned char unk_260[0x10];
    /* 0x270 */ Vec unk_270;
    /* 0x280 */ Vec unk_280;
    unsigned char unk_290[0x20];
    s32 unk_2B0;
    s32 unk_2B4;
    s32 unk_2B8;
    s32 unk_2BC;
    unsigned char unk_2C0[0x10];
    /* 0x2D0 */ Vec unk_2D0;
    unsigned char unk_2E0[0x10];
    s32 unk_2F0;
    unsigned char unk_2F4[4];
    s32 unk_2F8;
    s32 unk_2FC;
    unsigned char unk_300[0x1E9];
    u8 unk_4E9;
    unsigned char unk_4EA[0x1A];
    s32 unk_504;
    unsigned char unk_508[8];
    u128 unk_510;
} Obj2F8;

#ifdef __cplusplus
extern "C" {
#endif

void func_0016E4D0(Obj2F8 *arg0, Elem_006A6730 *arg1, s32 arg2, s32 arg3, s32 arg4);

#ifdef __cplusplus
}
#endif
#endif
