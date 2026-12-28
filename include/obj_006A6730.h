#ifndef OBJ_006A6730_H
#define OBJ_006A6730_H
#include "common.h"
#include "game_00/unit_001227B0.h"

/* The four rows of a matrix, reached as vectors by the matrix functions and copied as quadwords. */
typedef union Sub_006A6730 {
    /* 0x00 */ Vec v0[4];
    /* 0x00 */ u128 q0[4];
} Sub_006A6730;

/* The 0x50-byte block that the stacks of D_006A6730 hold: a matrix and the word after it.
   func_0012D430 writes -1 to the word, the scales and the projections clear it, and
   func_0012C8F0 keeps the bits both its operands have. */
typedef struct Elem_006A6730 {
    /* 0x00 */ Sub_006A6730 unk_0;
    /* 0x40 */ s32 unk_40;
} Elem_006A6730;

/* One vertex as func_00125350 stores it: the quads it copies from +0x16B0, +0x1690 and +0x16A0. */
typedef struct Elem_00125350 {
    /* 0x00 */ Quad unk_0;
    /* 0x10 */ Quad unk_10;
    /* 0x20 */ Quad unk_20;
} Elem_00125350;

/* One of the four blocks at +0x1710: func_0012CA60 reads unk_0 and writes unk_10. */
typedef struct Elem_00124500 {
    /* 0x00 */ Vec unk_0;
    /* 0x10 */ Vec unk_10;
    u8 pad_20[0x40];
} Elem_00124500;

/* The object func_00127FD0 returns at start-up, published in D_006A6730. cursor holds the top
   of each stack and unk_378 selects one; a function that changes a stack sets the stack's
   bit (0x100 << unk_378) in flags_350. func_001250F0 sends what the bits of flags_350 mark as
   changed before it starts a new run of vertices. */
typedef struct Obj_006A6730 {
    /* 0x0000 */ Obj_00123370 unk_0;
    u8 pad_1C[0x14];
    /* 0x0030 */ u64 unk_30;
    u8 pad_38[8];
    /* 0x0040 */ u64 unk_40;
    u8 pad_48[0x18];
    /* 0x0060 */ u64 unk_60;
    u8 pad_68[8];
    /* 0x0070 */ u64 unk_70;
    u8 pad_78[0x18];
    /* 0x0090 */ u8 unk_90;
    u8 pad_91[0x2BF];
    /* 0x0350 */ u32 flags_350;
    /* 0x0354 */ s32 unk_354;
    /* 0x0358 */ s32 unk_358;
    /* 0x035C */ u32 unk_35C;
    /* 0x0360 */ u32 flags_360;
    /* 0x0364 */ s32 unk_364;
    /* 0x0368 */ u64 unk_368[2];
    /* 0x0378 */ s32 unk_378;
    u8 pad_37C[0x4];
    /* 0x0380 */ Quad unk_380;
    /* 0x0390 */ Quad unk_390;
    /* 0x03A0 */ Vec unk_3A0;
    /* 0x03B0 */ Vec unk_3B0;
    /* 0x03C0 */ Elem_006A6730 unk_3C0;
    u8 pad_410[0x50];
    /* 0x0460 */ Elem_006A6730 unk_460;
    /* 0x04B0 */ Elem_006A6730 unk_4B0;
    /* 0x0500 */ Elem_006A6730 *cursor[4];
    u8 pad_510[0x1180];
    /* 0x1690 */ Quad unk_1690;
    /* 0x16A0 */ Quad unk_16A0;
    /* 0x16B0 */ Quad unk_16B0;
    /* 0x16C0 */ Elem_006A6730 unk_16C0;
    /* 0x1710 */ Elem_00124500 unk_1710[4];
    u8 pad_1890[0x10];
    /* 0x18A0 */ f32 unk_18A0;
    /* 0x18A4 */ f32 unk_18A4;
    u8 pad_18A8[0x18];
    /* 0x18C0 */ s32 unk_18C0[4];
    /* 0x18D0 */ Vec unk_18D0[4];
    /* 0x1910 */ Vec unk_1910[4];
    u8 pad_1950[0x710];
    /* 0x2060 */ u32 counter;
    u8 pad_2064[0xC];
    /* 0x2070 */ Elem_00125350 unk_2070[80];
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
void func_00127810(Obj_006A6730 *o, s32 arg1);
void func_00127840(Obj_006A6730 *o, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5);
void func_00127930(Obj_006A6730 *o, s32 arg1);
void func_00127BA0(Obj_006A6730 *o);
Obj_006A6730 *func_00127FD0(void *arg0);

#ifdef __cplusplus
}
#endif

/* writes m over the top of the selected stack */
static inline void inline_0012C380(Obj_006A6730 *o, Elem_006A6730 *m)
{
    *o->cursor[o->unk_378] = *m;
    o->flags_350 |= 0x100 << o->unk_378;
}

/* pushes a copy of m onto the selected stack */
static inline void inline_0013E530(Obj_006A6730 *o, Elem_006A6730 *m)
{
    o->cursor[o->unk_378][1] = *m;
    o->cursor[o->unk_378]++;
    o->flags_350 |= 0x100 << o->unk_378;
}

/* pops the selected stack */
static inline void inline_0013E530_2(Obj_006A6730 *o)
{
    o->cursor[o->unk_378]--;
    o->flags_350 |= 0x100 << o->unk_378;
}

static inline void inline_00156B40(Obj_006A6730 *o, f32 arg1, f32 arg2)
{
    o->unk_16B0.vec0.x = arg1;
    o->unk_16B0.vec0.y = arg2;
}

/* sets the point at +0x16A0 and sends it */
static inline void inline_00156B40_2(Obj_006A6730 *o, f32 x, f32 y, f32 z)
{
    o->unk_16A0.vec0.x = x;
    o->unk_16A0.vec0.y = y;
    o->unk_16A0.vec0.z = z;
    o->unk_16A0.vec0.w = 1.0f;
    func_00125350(o);
}

static inline void inline_00156B40_3(Obj_006A6730 *o, f32 arg1, f32 arg2, f32 arg3, f32 arg4)
{
    o->unk_1690.vec0.x = arg1;
    o->unk_1690.vec0.y = arg2;
    o->unk_1690.vec0.z = arg3;
    o->unk_1690.vec0.w = arg4;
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
    o->flags_350 |= ((arg1 ^ o->flags_360) & 0xF) << 4;
    o->flags_360 = arg1;
}
#endif
