#ifndef GAME_01_OBJ1F0_H
#define GAME_01_OBJ1F0_H
#include "common.h"
#include "obj_006A6730.h"
#include "game_01/obj530.h"
/* The object whose two quadwords at +0x10 and +0x30 are saved to and restored from
   the backup pair at +0x1F0/+0x200, agreed by func_00159E20, func_0015B500 and
   func_0015BA00. func_0015B500 writes the backup pair from +0x10/+0x30, func_0015BA00
   reads it back, and func_00159E20 restores from a second pair at +0x230/+0x240.
   The flag word at +0x60 takes bit 0x80000 in all three callers' families; it is u32
   because func_00159E20 and func_0015BA00 only ever OR into it. Two vtables reach this
   layout (D_0069CA00 slot +0x20 and D_0069CA40 slots +0x18/+0x20), so it is the shared
   part of a base class, not one class's object. func_00159400, the function in
   D_0069CA00 slot +0x20, calls func_00159E20 only while the owner's word at +0xC0 is 0. */
typedef struct Sub54 {
    unsigned char unk_00[0x54];
    int unk_54;
} Sub54;

typedef struct ObjCC {
    /* 0x00 */ Vec unk_00;
    Vec unk_10;
    Vec unk_20;
    u8 pad_30[0x30];
    s32 unk_60;
    u8 pad_64[0xC];
    f32 unk_70;
    u8 pad_74[0xC];
    Vec unk_80;
    u8 pad_90[0x10];
    Vec unk_A0;
    f32 unk_B0;
    u8 pad_B4[0xC];
    s32 unk_C0;
    unsigned char unk_C4[4];
    Sub54 *unk_C8;
} ObjCC;

typedef struct Obj1F0 {
    unsigned char unk_00[0x10];
    Quad unk_10;
    unsigned char unk_20[0x10];
    u128 unk_30;
    unsigned char unk_40[0x18];
    s32 unk_58;
    unsigned char unk_5C[4];
    u32 unk_60;
    u8 pad_64[0x2C];
    void *unk_90;
    u8 pad_94[0x1C];
    Elem_006A6730 unk_B0;
    u8 pad_100[0xD0];
    u8 unk_1D0;
    unsigned char unk_1D1[7];
    /* 0x1D8 */ s32 flags;
    unsigned char unk_1DC[4];
    struct Sub_0015B800 *unk_1E0;
    u8 pad_1E4[0xC];
    Quad unk_1F0;
    u128 unk_200;
    unsigned char unk_210[0x20];
    Quad unk_230;
    u128 unk_240;
    /* 0x250 */ Vec unk_250;
    unsigned char unk_260[4];
    Holder *unk_264;
    unsigned char unk_268[0x28];
    /* 0x290 */ Vec unk_290;
} Obj1F0;
#endif
