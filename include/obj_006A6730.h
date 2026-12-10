#ifndef OBJ_006A6730_H
#define OBJ_006A6730_H
#include "common.h"

/* The 0x50-byte block that the stacks of D_006A6730 hold. */
typedef struct Elem_006A6730 {
    /* 0x00 */ u128 unk_0;
    /* 0x10 */ u128 unk_10;
    /* 0x20 */ u128 unk_20;
    /* 0x30 */ u128 unk_30;
    /* 0x40 */ u128 unk_40;
} Elem_006A6730;

/* The object func_00127FD0 returns at start-up, published in D_006A6730. cursor holds the top
   of each stack and unk_378 selects one; a function that changes a stack sets the stack's
   bit (0x100 << unk_378) in unk_350. */
typedef struct Obj_006A6730 {
    u8 pad_0[0x70];
    /* 0x0070 */ u64 unk_70;
    u8 pad_78[0x18];
    /* 0x0090 */ u8 unk_90;
    u8 pad_91[0x2BF];
    /* 0x0350 */ u32 unk_350;
    u8 pad_354[0xC];
    /* 0x0360 */ u32 unk_360;
    u8 pad_364[0x14];
    /* 0x0378 */ s32 unk_378;
    u8 pad_37C[0x184];
    /* 0x0500 */ Elem_006A6730 *cursor[4];
    u8 pad_510[0x1180];
    /* 0x1690 */ Vec unk_1690;
    /* 0x16A0 */ Vec unk_16A0;
    /* 0x16B0 */ f32 unk_16B0;
    /* 0x16B4 */ f32 unk_16B4;
    u8 pad_16B8[0x8];
    /* 0x16C0 */ Elem_006A6730 unk_16C0;
    u8 pad_1710[0x190];
    /* 0x18A0 */ f32 unk_18A0;
    /* 0x18A4 */ f32 unk_18A4;
} Obj_006A6730;

#ifdef __cplusplus
extern "C" {
#endif

extern Obj_006A6730 *D_006A6730;

void func_00124080(Obj_006A6730 *o);
void func_00124110(Obj_006A6730 *o);
void func_001250F0(Obj_006A6730 *o, s32 arg1);
void func_00125260(Obj_006A6730 *o);
void func_00125350(Obj_006A6730 *o);
void func_00125D20(Obj_006A6730 *o, s32 arg1, s32 *arg2);
void func_00127040(Obj_006A6730 *o, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5);
void func_00127570(Obj_006A6730 *o, f32 arg1, f32 arg2, f32 arg3);
void func_001277C0(Obj_006A6730 *o, s32 arg1);
void func_00127840(Obj_006A6730 *o, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5);
void func_00127930(Obj_006A6730 *o, s32 arg1);
void func_00127BA0(Obj_006A6730 *o);
Obj_006A6730 *func_00127FD0(void *arg0);

#ifdef __cplusplus
}
#endif

static inline void inline_00156B40(Obj_006A6730 *o, f32 arg1, f32 arg2)
{
    o->unk_16B0 = arg1;
    o->unk_16B4 = arg2;
}

/* sets the point at +0x16A0 and sends it */
static inline void inline_00156B40_2(Obj_006A6730 *o, f32 x, f32 y, f32 z)
{
    o->unk_16A0.x = x;
    o->unk_16A0.y = y;
    o->unk_16A0.z = z;
    o->unk_16A0.w = 1.0f;
    func_00125350(o);
}

static inline void inline_00156B40_3(Obj_006A6730 *o, f32 arg1, f32 arg2, f32 arg3, f32 arg4)
{
    o->unk_1690.x = arg1;
    o->unk_1690.y = arg2;
    o->unk_1690.z = arg3;
    o->unk_1690.w = arg4;
}

/* stores a new word at +0x360: bits 12 and 13 are copied into bits 0 and 14 of the 64-bit
   word at +0x70 (the byte at +0x90 is set before each), and the low four bits that change
   are set, shifted up by four, in the word at +0x350 */
static inline void inline_00178990(Obj_006A6730 *o, u32 arg1)
{
    o->unk_90 = 1;
    o->unk_70 = (u64)((arg1 & 0x1000) >> 12) | (o->unk_70 & ~1);
    o->unk_90 = 1;
    o->unk_70 = (u64)(((arg1 & 0x2000) >> 13) << 14) | (o->unk_70 & ~0x4000);
    o->unk_350 |= ((arg1 ^ o->unk_360) & 0xF) << 4;
    o->unk_360 = arg1;
}
#endif
