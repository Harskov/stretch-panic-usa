#ifndef GAME_00_UNIT_0012C810_H
#define GAME_00_UNIT_0012C810_H
#include "obj_006A6730.h"
/* The matrix functions of unit_0012C810 other units call. A function that reads or writes
   only the four rows takes the rows; one that works on the whole 0x50-byte block takes the block. */
#ifdef __cplusplus
extern "C" {
#endif

void func_0012C810(Vec *src, Vec *dst);
void func_0012C840(Vec *a, Vec *b, Vec *out);
void func_0012C8C0(u128 *src, u128 *dst);
void func_0012C8F0(Elem_006A6730 *arg0, Elem_006A6730 *arg1);
void func_0012C950(Vec *m, Vec *v);
void func_0012C9C0(Vec *m, Vec *v, Vec *out);
void func_0012CA30(Vec *m, Vec *v);
void func_0012CA60(Vec *m, Vec *v, Vec *out);
void func_0012CA90(Elem_006A6730 *m, Elem_006A6730 *out);
void func_0012D430(Elem_006A6730 *arg0);
void func_0012D450(Elem_006A6730 *arg0, f32 arg1, f32 arg2, f32 arg3);
void func_0012D4E0(Elem_006A6730 *arg0, f32 arg1);
void func_0012D560(Elem_006A6730 *arg0, f32 arg1);
void func_0012D5E0(Elem_006A6730 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
void func_0012D900(Elem_006A6730 *arg0, f32 arg1);
void func_0012D9E0(Elem_006A6730 *arg0, f32 arg1);
void func_0012DAC0(Elem_006A6730 *arg0, f32 arg1);
void func_0012DBA0(Elem_006A6730 *arg0, f32 arg1, f32 arg2, f32 arg3);
void func_0012DD20(Elem_006A6730 *arg0, Vec *arg1);
void func_0012DDB0(Elem_006A6730 *arg0, f32 arg1, f32 arg2, f32 arg3);
void func_0012DE80(Elem_006A6730 *arg0, f32 arg1);

#ifdef __cplusplus
}
#endif

/* The four below change the top of the stack that D_006A6730 selects and set the stack's bit. */
static inline void inline_0012C380_2(Obj_006A6730 *o)
{
    func_0012D430(o->cursor[o->unk_378]);
    o->flags_350 |= 0x100 << o->unk_378;
}

static inline void inline_0015C300(Obj_006A6730 *o, f32 x, f32 y, f32 z)
{
    func_0012D450(o->cursor[o->unk_378], x, y, z);
    o->flags_350 |= 0x100 << o->unk_378;
}

static inline void inline_0015C300_2(Obj_006A6730 *o, f32 x, f32 y, f32 z)
{
    func_0012DBA0(o->cursor[o->unk_378], x, y, z);
    o->flags_350 |= 0x100 << o->unk_378;
}

static inline void inline_001667C0(Obj_006A6730 *o, f32 angle)
{
    func_0012D9E0(o->cursor[o->unk_378], angle);
    o->flags_350 |= 0x100 << o->unk_378;
}
#endif
