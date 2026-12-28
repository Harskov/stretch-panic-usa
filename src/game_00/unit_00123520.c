#include "common.h"
#include "vec.h"
#include "obj_006A6730.h"
#include "game_00/unit_0012C810.h"
#include "mw_runtime.h"
#include "game_00/unit_0012AA40.h"

typedef struct Obj_00123F70 {
    /* 0x00 */ f32 unk_0;
    /* 0x04 */ f32 unk_4;
    /* 0x08 */ char *unk_8;
    /* 0x0C */ s32 unk_C;
    /* 0x10 */ struct Obj_00123F70 *next;
} Obj_00123F70;

s32 sprintf(char *s, const char *fmt, ...);

extern char gFormat_69B3D8[];

extern Obj_00123F70 *D_006A6738;

typedef struct Obj_001238B0 {
    u8 unk_0[4];
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ s32 unk_8;
} Obj_001238B0;

extern s32 D_0069C270;

extern volatile u64 D_0019F4A0;

extern volatile u64 D_0019F4A8;

void func_00125530(Obj_006A6730 *arg0, u32 arg1, Elem_00125350 *arg2);

void FlushCache(s32 operation);

void sceDmaSend(void *d, void *tag);

void func_00123590(Obj_00123370 *o);

void func_001247B0(Obj_006A6730 *o);

typedef struct Obj_00124900 {
    /* 0x00 */ f32 unk_0;
    /* 0x04 */ f32 unk_4;
    /* 0x08 */ f32 unk_8;
    /* 0x0C */ f32 unk_C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u64 unk_20;
    /* 0x28 */ u64 unk_28;
} Obj_00124900;

void func_00124500(Obj_006A6730 *arg0);

void func_00124AE0(Obj_006A6730 *arg0);

void func_00124BC0(Obj_006A6730 *arg0);

void func_00124CD0(Obj_006A6730 *arg0);

void func_00124E10(Obj_006A6730 *arg0);

extern s32 D_0019F300[];

extern s32 D_0019F380[];

typedef union Obj_00125530 {
    /* 0x00 */ u128 q0;
    /* 0x00 */ u64 w0[2];
} Obj_00125530;

extern u128 D_0019F810[][2];

f32 cosf(f32);

f32 sinf(f32);

void func_0012CB10(Elem_006A6730 *arg0, Elem_006A6730 *arg1);

/* Sends the current buffer when it holds anything: clears the ID bits (28-30) of the last
   tag written, flushes the data cache, and starts the transfer on the object's channel. */
void func_00123520(Obj_00123370 *o)
{
    if (o->unk_8->cursor != o->unk_8->unk_0) {
        o->unk_8->cursor[-2] &= ~0x70000000;
        FlushCache(0);
        sceDmaSend(o->unk_0, o->unk_8->unk_0);
    }
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00123590);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00123620);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00123700);

Obj_0012AF20 *func_00123850(Obj_0012AF20 *arg0, s16 arg1)
{
    if (arg0 != 0) {
        arg0->unk_0 = &D_0069C270;
        __dla__FPv(arg0->unk_20);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

s32 func_001238B0(Obj_001238B0 *o)
{
    return o->unk_4 != o->unk_8;
}

/* Empties the list func_00123F70 pushes nodes on; the nodes are not freed here. */
void func_001238D0(void)
{
    D_006A6738 = 0;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_001238E0);

/* Stores the four float arguments into the vector arg0 points to. */
void func_00123F50(Vec *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4)
{
    arg0->x = arg1;
    arg0->y = arg2;
    arg0->z = arg3;
    arg0->w = arg4;
}

/* Allocates a node, formats arg2 into a fresh 16-byte buffer and pushes the
   node on the D_006A6738 list. */
void func_00123F70(f32 arg0, f32 arg1, f32 arg2)
{
    Obj_00123F70 *o = __nw__FUi(0x14);

    o->unk_0 = arg0;
    o->unk_4 = arg1;
    o->unk_8 = func_001006F0(0x10);
    o->unk_C = 1;
    o->next = D_006A6738;
    sprintf(o->unk_8, gFormat_69B3D8, arg2);
    D_006A6738 = o;
}

void func_00124010(char *arg0, f32 arg1, f32 arg2)
{
    Obj_00123F70 *o = __nw__FUi(0x14);

    o->unk_0 = arg1;
    o->unk_4 = arg2;
    o->unk_8 = arg0;
    o->unk_C = 0;
    o->next = D_006A6738;
    D_006A6738 = o;
}

/* Flips between two frame buffers: 0x12000070 and 0x12000090 are the GS's DISPFB1 and
   DISPFB2 registers, whose low nine bits (FBP) give the displayed buffer's base. */
void func_00124080(Obj_006A6730 *arg0)
{
    arg0->unk_364 = (u8)((arg0->unk_364 != 0) ^ 1);
    D_0019F4A0 = arg0->unk_368[arg0->unk_364] | (D_0019F4A0 & ~0x1FF);
    D_0019F4A8 = arg0->unk_368[arg0->unk_364] | (D_0019F4A8 & ~0x1FF);
    *(volatile u64 *)0x12000070 = D_0019F4A0;
    *(volatile u64 *)0x12000090 = D_0019F4A8;
}

/* Swaps to the other of the two halves at 0xC, then copies the current buffer base
   into the low nine bits of the word at 0x30, probably a DISPFB value as in
   func_00124080. */
void func_00124110(Obj_006A6730 *o)
{
    u64 v;

    func_00123520(&o->unk_0);
    o->unk_0.unk_4 = (u8)!o->unk_0.unk_4;
    o->unk_0.unk_8 = &o->unk_0.unk_C[o->unk_0.unk_4];
    func_00123590(&o->unk_0);
    v = o->unk_368[o->unk_364];
    o->unk_90 = 1;
    o->unk_30 = v | (o->unk_30 & ~0x1FF);
    func_001247B0(o);
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_001241A0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_001242D0);

void func_00124360(Obj_006A6730 *arg0, f32 arg1, f32 arg2)
{
    f32 v = -0.5f * (arg2 + arg1);

    arg0->unk_380.vec0.z = v;
    arg0->unk_390.vec0.z = -v;
    arg0->flags_350 |= 0x1000;
}

void func_00124390(Obj_006A6730 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4)
{
    arg0->unk_380.vec0.x = 0.5f * arg3;
    arg0->unk_380.vec0.y = -0.5f * arg4;
    arg0->unk_390.vec0.x = arg1;
    arg0->unk_390.vec0.y = arg2;
    arg0->flags_350 |= 0x1000;
}

void func_001243D0(Obj_006A6730 *arg0)
{
    arg0->cursor[0][1] = arg0->cursor[0][0];
    arg0->cursor[1][1] = arg0->cursor[1][0];
    arg0->cursor[2][1] = arg0->cursor[2][0];
    arg0->cursor[3][1] = arg0->cursor[3][0];
    arg0->cursor[0] += 1;
    arg0->cursor[1] += 1;
    arg0->cursor[2] += 1;
    arg0->cursor[3] += 1;
}

void func_001244C0(Obj_006A6730 *arg0)
{
    arg0->cursor[0] -= 1;
    arg0->cursor[1] -= 1;
    arg0->cursor[2] -= 1;
    arg0->cursor[3] -= 1;
    arg0->flags_350 |= 0xF00;
}

/* Recomputes the matrices whose stacks flags_350 marks as changed, then the vectors that depend
   on them. */
void func_00124500(Obj_006A6730 *arg0)
{
    if (arg0->flags_350 & 0x100) {
        func_0012CB10(arg0->cursor[0], &arg0->unk_460);
    }
    if (arg0->flags_350 & 0x700) {
        arg0->unk_4B0 = *arg0->cursor[1];
        func_0012C8F0(&arg0->unk_4B0, arg0->cursor[0]);
        arg0->unk_3C0 = *arg0->cursor[2];
        func_0012C8F0(&arg0->unk_3C0, &arg0->unk_4B0);
    }

    /* the source vector is at a fixed address in the scratchpad */
    func_0012C9C0(arg0->cursor[1]->unk_0.v0, (Vec *)0x70000BC0, &arg0->unk_3A0);
    func_0012C9C0(arg0->cursor[0]->unk_0.v0, &arg0->unk_3A0, &arg0->unk_3B0);

    func_0012CA60(arg0->unk_460.unk_0.v0, &arg0->unk_1710[0].unk_0, &arg0->unk_1710[0].unk_10);
    func_0012CA60(arg0->unk_460.unk_0.v0, &arg0->unk_1710[1].unk_0, &arg0->unk_1710[1].unk_10);
    func_0012CA60(arg0->unk_460.unk_0.v0, &arg0->unk_1710[2].unk_0, &arg0->unk_1710[2].unk_10);
    func_0012CA60(arg0->unk_460.unk_0.v0, &arg0->unk_1710[3].unk_0, &arg0->unk_1710[3].unk_10);

    if (arg0->flags_360 & 0x80) {
        switch (arg0->unk_18C0[0]) {
        case 1:
            func_0012C9C0(arg0->cursor[0]->unk_0.v0, &arg0->unk_18D0[0], &arg0->unk_1910[0]);
            break;
        case 2:
            func_0012C9C0(arg0->unk_4B0.unk_0.v0, &arg0->unk_18D0[0], &arg0->unk_1910[0]);
            break;
        case 3:
            func_0012C9C0(arg0->unk_4B0.unk_0.v0, &arg0->unk_18D0[0], &arg0->unk_1910[0]);
            break;
        }
        switch (arg0->unk_18C0[1]) {
        case 1:
            func_0012C9C0(arg0->cursor[0]->unk_0.v0, &arg0->unk_18D0[1], &arg0->unk_1910[1]);
            break;
        case 2:
            func_0012C9C0(arg0->unk_4B0.unk_0.v0, &arg0->unk_18D0[1], &arg0->unk_1910[1]);
            break;
        case 3:
            func_0012C9C0(arg0->unk_4B0.unk_0.v0, &arg0->unk_18D0[1], &arg0->unk_1910[1]);
            break;
        }
        switch (arg0->unk_18C0[2]) {
        case 1:
            func_0012C9C0(arg0->cursor[0]->unk_0.v0, &arg0->unk_18D0[2], &arg0->unk_1910[2]);
            break;
        case 2:
            func_0012C9C0(arg0->unk_4B0.unk_0.v0, &arg0->unk_18D0[2], &arg0->unk_1910[2]);
            break;
        }
        switch (arg0->unk_18C0[3]) {
        case 1:
            func_0012C9C0(arg0->cursor[0]->unk_0.v0, &arg0->unk_18D0[3], &arg0->unk_1910[3]);
            break;
        case 2:
            func_0012C9C0(arg0->unk_4B0.unk_0.v0, &arg0->unk_18D0[3], &arg0->unk_1910[3]);
            break;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_001247B0);

void func_00124900(Obj_006A6730 *arg0)
{
    Obj_00124900 *p;

    p = func_001006F0(0x30);
    func_00123480(&arg0->unk_0, 1, (u64)0x6C038000 << 32, 3, p);
    func_00123480(&arg0->unk_0, 0, (u64)0x14000000 << 32, 0, 0);
    p->unk_0 = 255.0f;
    p->unk_4 = 255.0f;
    p->unk_8 = 255.0f;
    p->unk_C = 128.0f;
    p->unk_10 = 4095.0f;
    p->unk_14 = 0.0f;
    p->unk_18 = 0.5f;
    p->unk_1C = 0.5f;
    p->unk_20 = 0x8000;
    p->unk_28 = 0;
}

void func_001249B0(Obj_006A6730 *arg0)
{
    u128 *q;

    q = func_001006F0(0x20);
    func_00123480(&arg0->unk_0, 1, (u64)0x6C028000 << 32, 2, q);
    func_00123480(&arg0->unk_0, 0, (u64)0x14000008 << 32, 0, 0);
    q[0] = arg0->unk_380.unk_0;
    q[1] = arg0->unk_390.unk_0;
    arg0->flags_350 &= ~0x1000;
}

void func_00124A50(Obj_006A6730 *arg0)
{
    u128 *q;

    q = func_001006F0(0x40);
    func_00123480(&arg0->unk_0, 1, (u64)0x6C048000 << 32, 4, q);
    func_00123480(&arg0->unk_0, 0, (u64)0x1400000E << 32, 0, 0);
    func_0012C8C0(arg0->cursor[3]->unk_0.q0, q);
    arg0->flags_350 &= ~0x800;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00124AE0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00124BC0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00124CD0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00124E10);

/* Makes two perpendicular vectors at the angle arg3, arg1 and arg2 long, and multiplies both by the
   matrix at 0x4B0. Then sends each sum and difference of the two to func_00125350 with its own pair
   of 0 and 1 at 0x16B0: probably the corners of a textured rectangle. */
void func_00124EC0(Obj_006A6730 *o, f32 arg1, f32 arg2, f32 arg3)
{
    Vec across;
    Vec up;

    func_001250F0(o, 4);
    inline_00157920(&across, cosf(arg3), sinf(arg3), 0.0f, 0.0f);
    inline_00157920(&up, -across.y, across.x, 0.0f, 0.0f);
    inline_00156B40_4(&across, &across, arg1);
    inline_00156B40_4(&up, &up, arg2);
    func_0012C950(o->unk_4B0.unk_0.v0, &across);
    func_0012C950(o->unk_4B0.unk_0.v0, &up);

    /* 0.5019608f is 128 / 255 */
    inline_00157920(&o->unk_1690.vec0, 0.5019608f, 0.5019608f, 0.5019608f, 1.0f);

    o->unk_16B0.vec0.x = 1.0f;
    o->unk_16B0.vec0.y = 0.0f;
    inline_00157920(&o->unk_16A0.vec0, -across.x - up.x, -across.y - up.y, -across.z - up.z, 1.0f);
    func_00125350(o);
    o->unk_16B0.vec0.x = 1.0f;
    o->unk_16B0.vec0.y = 1.0f;
    inline_00157920(&o->unk_16A0.vec0, -across.x + up.x, -across.y + up.y, -across.z + up.z, 1.0f);
    func_00125350(o);
    o->unk_16B0.vec0.x = 0.0f;
    o->unk_16B0.vec0.y = 0.0f;
    inline_00157920(&o->unk_16A0.vec0, across.x - up.x, across.y - up.y, across.z - up.z, 1.0f);
    func_00125350(o);
    o->unk_16B0.vec0.x = 0.0f;
    o->unk_16B0.vec0.y = 1.0f;
    inline_00157920(&o->unk_16A0.vec0, across.x + up.x, across.y + up.y, across.z + up.z, 1.0f);
    func_00125350(o);
    func_00125260(o);
}

void func_001250F0(Obj_006A6730 *arg0, s32 arg1)
{
    u32 bits;

    arg0->counter = 0;
    func_001247B0(arg0);
    func_00124500(arg0);
    if (arg0->flags_350 & 0x1000) {
        func_001249B0(arg0);
    }
    if (arg0->flags_350 & 0x800) {
        func_00124A50(arg0);
    }
    if (arg0->flags_350 & 0xF) {
        func_00124BC0(arg0);
    }
    if (arg0->flags_350 & 0x2300) {
        func_00124AE0(arg0);
    }
    if (arg0->flags_350 & 0x7F0) {
        func_00124CD0(arg0);
    }
    if (arg0->flags_350 & 0x4000) {
        func_00124E10(arg0);
    }
    arg0->unk_354 = ((arg0->flags_360 >> 4) & 0xF) | D_0019F300[arg1];
    if (arg0->unk_354 != arg0->unk_358) {
        arg0->unk_358 = arg0->unk_354;
        func_001234E0(&arg0->unk_0, D_0019F380[arg0->unk_354]);
    }
    bits = arg0->flags_360;
    arg0->unk_35C = arg1
        | (((bits & 0x200) >> 9) << 3)
        | (((bits & 0x100) >> 8) << 5)
        | (((bits & 0x400) >> 10) << 6)
        | (((bits & 0x800) >> 11) << 4);
}

void func_00125260(Obj_006A6730 *arg0)
{
    switch (arg0->unk_35C & 7) {
    case 0:
        if (arg0->counter == 0) {
            return;
        }
        break;
    case 1:
        arg0->counter = arg0->counter & ~1;
    case 2:
        if (arg0->counter < 2) {
            return;
        }
        break;
    case 3:
        arg0->counter = arg0->counter - arg0->counter % 3;
    case 4:
    case 5:
        if (arg0->counter < 3) {
            return;
        }
        break;
    case 6:
        arg0->counter = arg0->counter & ~1;
        if (arg0->counter < 2) {
            return;
        }
        break;
    }
    func_00125530(arg0, arg0->counter, arg0->unk_2070);
}

// Appends one entry of three quads to the 80-entry buffer at 0x2070; when the buffer
// fills, hands it to func_00125530 and, by the mode in unk_35C & 7, carries the last
// one or two entries over to the head (probably strip and fan continuation).
void func_00125350(Obj_006A6730 *arg0)
{
    arg0->unk_2070[arg0->counter].unk_0 = arg0->unk_16B0;
    arg0->unk_2070[arg0->counter].unk_10 = arg0->unk_1690;
    arg0->unk_2070[arg0->counter].unk_20 = arg0->unk_16A0;
    arg0->counter++;
    if (arg0->counter == 80) {
        switch (arg0->unk_35C & 7) {
        case 0:
            func_00125530(arg0, 80, arg0->unk_2070);
            arg0->counter = 0;
            break;
        case 1:
            func_00125530(arg0, 80, arg0->unk_2070);
            arg0->counter = 0;
            break;
        case 2:
            func_00125530(arg0, 80, arg0->unk_2070);
            arg0->unk_2070[0] = arg0->unk_2070[79];
            arg0->counter = 1;
            break;
        case 3:
            /* 78: the whole triples of 80 entries */
            func_00125530(arg0, 78, arg0->unk_2070);
            arg0->unk_2070[0] = arg0->unk_2070[78];
            arg0->unk_2070[1] = arg0->unk_2070[79];
            arg0->counter = 2;
            break;
        case 4:
            func_00125530(arg0, 80, arg0->unk_2070);
            arg0->unk_2070[0] = arg0->unk_2070[78];
            arg0->unk_2070[1] = arg0->unk_2070[79];
            arg0->counter = 2;
            break;
        case 5:
            func_00125530(arg0, 80, arg0->unk_2070);
            arg0->unk_2070[1] = arg0->unk_2070[79];
            arg0->counter = 2;
            break;
        case 6:
            func_00125530(arg0, 80, arg0->unk_2070);
            arg0->counter = 0;
            break;
        }
    }
}

/* Builds a packet of one header quadword followed by arg1 blocks of three quadwords
   copied from arg2. The header is probably a GIF tag for three registers a block (0x412:
   ST, RGBAQ, XYZF2). */
void func_00125530(Obj_006A6730 *arg0, u32 arg1, Elem_00125350 *arg2)
{
    u32 n;
    Obj_00125530 *pkt;
    u32 i;

    func_00123400(&arg0->unk_0, 0, 2, D_0019F810[arg0->unk_35C]);
    n = arg1 * 3 + 1;
    pkt = func_001006F0((u64)n * 16);
    func_00123480(&arg0->unk_0, 1, ((u64)n << 48) | ((u64)0x6C008000 << 32), n, &pkt->q0);
    func_00123480(&arg0->unk_0, 0, (u64)0x17000000 << 32, 0, 0);
    pkt->w0[0] = (u64)arg1 | 0x8000 | ((u64)((arg0->unk_35C & 7) | 0x250) << 47) | ((u64)0x30000000 << 32);
    pkt->w0[1] = 0x412;
    pkt++;
    for (i = 0; i < arg1; i++) {
        pkt[0].q0 = arg2->unk_0.unk_0;
        pkt[1].q0 = arg2->unk_10.unk_0;
        pkt[2].q0 = arg2->unk_20.unk_0;
        pkt += 3;
        arg2++;
    }
}
