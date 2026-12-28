#include "common.h"
#include "game_00/unit_001227B0.h"
#include "mw_runtime.h"

extern "C" {

Sub_00123370 *sceDmaGetChan(s32 id);

typedef struct Obj_00122870 {
    /* 0x00 */ u8 pad_0[0x25];
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26;
} Obj_00122870;

extern s32 D_0069C250;

extern s32 D_001972C0;

extern s32 D_001972C4;

extern s32 D_001972C8;

extern s32 D_001972CC;

extern s32 *D_001972D0;

extern s64 D_006A6728;

typedef struct Elem_00122FE0 {
    /* 0x00 */ u64 unk_0;
    /* 0x08 */ s32 *unk_8;
    /* 0x0C */ u16 unk_C;
    /* 0x0E */ u16 unk_E;
} Elem_00122FE0;

typedef struct Elem_00123150 {
    /* 0x00 */ u64 unk_0;
    /* 0x08 */ u64 unk_8;
    /* 0x10 */ u64 unk_10;
    /* 0x18 */ u64 unk_18;
    /* 0x20 */ u64 unk_20;
    /* 0x28 */ u64 unk_28;
    /* 0x30 */ u64 unk_30;
    /* 0x38 */ u64 unk_38;
} Elem_00123150;

typedef struct Obj_00122FE0 {
    /* 0x00 */ s32 unk_0;
    /* 0x04 */ s32 pad_4;
    /* 0x08 */ s32 unk_8;
    /* 0x0C */ u32 unk_C;
    /* 0x10 */ Elem_00122FE0 *unk_10;
    /* 0x14 */ Elem_00123150 *unk_14;
    /* 0x18 */ struct Obj_00122FE0 *link_18;
    /* 0x1C */ struct Obj_00122FE0 *link_1C;
} Obj_00122FE0;

void func_00122FE0(Obj_00122FE0 *o, u32 i);

extern s32 D_006A6718;

s32 func_00123080(Obj_00122FE0 *o, s32 i);

class Elem_00122800 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
};

extern "C" void func_00122800(void *arg0, u32 arg1, Elem_00122800 **arg2);

s32 **func_001227B0(s32 **arg0, s16 arg1)
{
    if (arg0 != 0) {
        *arg0 = &D_0069C250;
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

void func_00122800(void *arg0, u32 arg1, Elem_00122800 **arg2)
{
    u32 i;

    for (i = 0; i < arg1; i++) {
        if (arg2[i] != 0) {
            arg2[i]->m2();
        }
    }
}

void func_00122870(Obj_00122870 *o)
{
    o->unk_25 = 0;
    o->unk_26 = 0;
}

void func_00122880(void)
{
    D_006A6728 = 0;
    D_001972C0 = 0;
    D_001972C4 = 0;
    D_001972C8 = 0;
    D_001972CC = 0;
    D_001972D0 = &D_001972C0;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_001227B0", func_001228C0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_001227B0", func_00122AE0);

/* A deleting destructor: clears the entries, frees the two arrays and unlinks the object
   from its two-way list, whose heads are the words func_00122880 clears at D_001972C0. */
Obj_00122FE0 *func_00122C30(Obj_00122FE0 *o, s16 arg1)
{
    if (o != 0) {
        func_00122FE0(o, 0);
        __dla__FPv(o->unk_14);
        __dla__FPv(o->unk_10);
        if (o->link_1C != 0) {
            o->link_1C->link_18 = o->link_18;
        }
        if (o->link_18 != 0) {
            o->link_18->link_1C = o->link_1C;
        } else {
            (&D_001972C0 + o->unk_0 * 2)[o->unk_8] = (s32)o->link_1C;
        }
        if (arg1 > 0) {
            __dl__FPv(o);
        }
    }
    return o;
}

/* Walks the entries from i in the order func_00122FE0 visits them (children 4*i+1 .. 4*i+4):
   an entry whose pointer is set gives -1; one whose half-word at +0xC equals D_006A6718 gives
   its index when func_00123080 accepts it, else -1; otherwise the first child result not -1. */
s32 func_00122CF0(Obj_00122FE0 *o, s32 i)
{
    s32 r;

    if (o->unk_10[i].unk_8 != 0)
        return -1;
    if (D_006A6718 == o->unk_10[i].unk_C)
        return func_00123080(o, i) ? i : -1;
    i *= 4;
    r = func_00122CF0(o, i + 1);
    if (~r)
        return r;
    r = func_00122CF0(o, i + 2);
    if (~r)
        return r;
    r = func_00122CF0(o, i + 3);
    if (~r)
        return r;
    return func_00122CF0(o, i + 4);
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_001227B0", func_00122DE0);

/* Clears the entry at index i (the word its pointer refers to, the pointer, the first doubleword), then visits the four children 4*i+1 .. 4*i+4 while i is below the count. */
void func_00122FE0(Obj_00122FE0 *o, u32 i)
{
    s32 *p = o->unk_10[i].unk_8;

    if (p != 0) {
        *p = 0;
        o->unk_10[i].unk_8 = 0;
        o->unk_10[i].unk_0 = 0;
    }
    if (i < o->unk_C) {
        i *= 4;
        func_00122FE0(o, i + 1);
        func_00122FE0(o, i + 2);
        func_00122FE0(o, i + 3);
        func_00122FE0(o, i + 4);
    }
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_001227B0", func_00123080);

/* Fills entry i and its 0x40-byte packet (probably a GIF tag and three GS register writes,
   0x50, 0x52 and 0x53), then visits the four children 4*i+1 .. 4*i+4 while i is below the
   count, each one level smaller and arg2 advanced by a quarter step. */
void func_00123150(Obj_00122FE0 *o, u32 i, u32 arg2, u32 arg3, u32 arg4)
{
    u32 n;
    u32 m;
    u32 k;
    u32 step;

    o->unk_10[i].unk_0 = 0;
    o->unk_10[i].unk_8 = 0;
    o->unk_10[i].unk_C = arg3;
    o->unk_10[i].unk_E = arg2 >> 6;
    if (arg3 < 7)
        n = 1;
    else
        n = 1 << (arg3 - 6);
    o->unk_14[i].unk_0 = 0x1000000000008003;
    m = 1 << arg3;
    o->unk_14[i].unk_8 = 0xE;
    o->unk_14[i].unk_10 = ((u64)n << 48) | ((u64)o->unk_10[i].unk_E << 32) | ((u64)(u32)(o->unk_8 * 10) << 56);
    o->unk_14[i].unk_18 = 0x50;
    o->unk_14[i].unk_20 = (u64)m | ((u64)m << 32);
    o->unk_14[i].unk_28 = 0x52;
    o->unk_14[i].unk_30 = 0;
    o->unk_14[i].unk_38 = 0x53;
    if (i < o->unk_C) {
        i *= 4;
        func_00123150(o, i + 1, arg2, arg3 - 1, arg4);
        k = 1 << (arg3 - 1);
        step = arg4 * (k * k) / 4;
        func_00123150(o, i + 2, arg2 + step, arg3 - 1, arg4);
        func_00123150(o, i + 3, arg2 + step * 2, arg3 - 1, arg4);
        func_00123150(o, i + 4, arg2 + step * 3, arg3 - 1, arg4);
    }
}

/* Takes DMA channel 1, sets bit 6 of its control word, and allocates two 0x80000-byte buffers,
   each entry's second pointer starting at its first. */
Obj_00123370 *func_00123370(Obj_00123370 *o)
{
    o->unk_0 = sceDmaGetChan(1);
    o->unk_0->unk_0 = 1;
    o->unk_4 = 0;
    o->unk_8 = &o->unk_C[o->unk_4];
    o->unk_C[0].unk_0 = (u64 *)func_001006F0(0x80000);
    o->unk_C[1].unk_0 = (u64 *)func_001006F0(0x80000);
    o->unk_C[0].cursor = o->unk_C[0].unk_0;
    o->unk_C[1].cursor = o->unk_C[1].unk_0;
    return o;
}

/* Appends one quadword to the current buffer: a tag word built from the three arguments
   (bits 28-29 set) and a second word carrying arg2 in its upper half. */
void func_00123400(Obj_00123370 *o, s32 arg1, u32 arg2, void *arg3)
{
    o->unk_8->cursor[0] = ((u64)(u32)arg3 << 32) | ((u64)arg2 | ((s64)arg1 << 16) | 0x30000000);
    o->unk_8->cursor[1] = ((u64)arg2 << 32) | 0x5100000011000000;
    o->unk_8->cursor += 2;
}

/* Appends one quadword to the current buffer: a tag word built from arg1, arg3 and arg4
   (bits 28-29 set, arg4 in the upper half) and a second word that is arg2 as given. */
void func_00123480(Obj_00123370 *o, s32 arg1, s64 arg2, u32 arg3, void *arg4)
{
    o->unk_8->cursor[0] = ((u64)(u32)arg4 << 32) | ((u64)arg3 | ((u64)arg1 << 16) | 0x30000000);
    o->unk_8->cursor[1] = arg2;
    o->unk_8->cursor += 2;
}

/* Appends one quadword to the current buffer: a tag word with arg1 in its upper half and 0x50000000 set, then a zero word. */
void func_001234E0(Obj_00123370 *o, u32 arg1)
{
    o->unk_8->cursor[0] = ((u64)arg1 << 32) | 0x50000000;
    o->unk_8->cursor[1] = 0;
    o->unk_8->cursor += 2;
}

}
