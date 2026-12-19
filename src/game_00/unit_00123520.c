#include "common.h"
#include "vec.h"

typedef struct Obj_00123F70 {
    /* 0x00 */ f32 unk_0;
    /* 0x04 */ f32 unk_4;
    /* 0x08 */ char *unk_8;
    /* 0x0C */ s32 unk_C;
    /* 0x10 */ struct Obj_00123F70 *next;
} Obj_00123F70;

void *__nw__FUi(u32 size);

void *func_001006F0(s32 size);

s32 sprintf(char *s, const char *fmt, ...);

extern char gFormat_69B3D8[];

extern Obj_00123F70 *D_006A6738;

typedef struct Obj_001238B0 {
    u8 unk_0[4];
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ s32 unk_8;
} Obj_001238B0;

typedef struct Obj_00124360 {
    u8 pad_0[0x350];
    /* 0x350 */ s32 unk_350;
    u8 pad_354[0x2C];
    /* 0x380 */ f32 unk_380;
    /* 0x384 */ f32 unk_384;
    /* 0x388 */ f32 unk_388;
    u8 pad_38C[4];
    /* 0x390 */ f32 unk_390;
    /* 0x394 */ f32 unk_394;
    /* 0x398 */ f32 unk_398;
} Obj_00124360;

typedef struct Obj_00123850 {
    /* 0x00 */ s32 *unk_0;
    u8 pad_4[0x1C];
    /* 0x20 */ void *unk_20;
} Obj_00123850;

extern s32 D_0069C270;

void __dl__FPv(void *p);

void __dla__FPv(void *p);

typedef struct Obj_00124080 {
    u8 pad_0[0x364];
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ u64 unk_368[2];
} Obj_00124080;

extern volatile u64 D_0019F4A0;

extern volatile u64 D_0019F4A8;

typedef struct Blk_001243D0 {
    /* 0x00 */ u128 unk_0;
    /* 0x10 */ u128 unk_10;
    /* 0x20 */ u128 unk_20;
    /* 0x30 */ u128 unk_30;
    /* 0x40 */ u128 unk_40;
} Blk_001243D0;

typedef struct Obj_001243D0 {
    u8 pad_0[0x500];
    /* 0x500 */ Blk_001243D0 *cursor_500;
    /* 0x504 */ Blk_001243D0 *cursor_504;
    /* 0x508 */ Blk_001243D0 *cursor_508;
    /* 0x50C */ Blk_001243D0 *cursor_50C;
} Obj_001243D0;

typedef struct Elem_00125350 {
    /* 0x00 */ Quad unk_0;
    /* 0x10 */ Quad unk_10;
    /* 0x20 */ Quad unk_20;
} Elem_00125350;

typedef struct Obj_00125260 {
    u8 pad_0[0x35C];
    /* 0x35C */ u32 unk_35C;
    u8 pad_360[0x150];
    /* 0x4B0 */ Vec unk_4B0[4];
    u8 pad_4F0[0x11A0];
    /* 0x1690 */ Quad unk_1690;
    /* 0x16A0 */ Quad unk_16A0;
    /* 0x16B0 */ Quad unk_16B0;
    u8 pad_16C0[0x9A0];
    /* 0x2060 */ u32 unk_2060;
    u8 pad_2064[0xC];
    /* 0x2070 */ Elem_00125350 unk_2070[80];
} Obj_00125260;

void func_00125530();

typedef struct Obj_001244C0 {
    u8 pad_0[0x350];
    /* 0x350 */ s32 unk_350;
    u8 pad_354[0x1AC];
    /* 0x500 */ s32 unk_500;
    /* 0x504 */ s32 unk_504;
    /* 0x508 */ s32 unk_508;
    /* 0x50C */ s32 unk_50C;
} Obj_001244C0;

typedef struct Sub_00123520 {
    /* 0x00 */ u64 *unk_0;
    /* 0x04 */ u64 *unk_4;
} Sub_00123520;

typedef struct Obj_00123520 {
    /* 0x00 */ void *unk_0;
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ Sub_00123520 *unk_8;
    /* 0x0C */ Sub_00123520 unk_C[2];
    u8 pad_1C[0x14];
    /* 0x30 */ u64 unk_30;
    u8 pad_38[0x58];
    /* 0x90 */ u8 unk_90;
    u8 pad_91[0x2D3];
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ u64 unk_368[2];
} Obj_00123520;

void FlushCache(s32 operation);

void sceDmaSend(void *d, void *tag);

void func_00123590();

void func_001247B0();

typedef struct Obj_001249B0 {
    u8 pad_0[0x350];
    /* 0x350 */ s32 unk_350;
    u8 pad_354[0x8];
    /* 0x35C */ u32 unk_35C;
    u8 pad_360[0x20];
    /* 0x380 */ u128 unk_380;
    /* 0x390 */ u128 unk_390;
    u8 pad_3A0[0x16C];
    /* 0x50C */ s32 unk_50C;
} Obj_001249B0;

void func_00123480(Obj_001249B0 *arg0, s32 arg1, u64 arg2, s32 arg3, u128 *arg4);

void func_0012C8C0(s32 arg0, u128 *arg1);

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

typedef struct Obj_001250F0 {
    u8 pad_0[0x350];
    /* 0x350 */ s32 flags_350;
    /* 0x354 */ s32 unk_354;
    /* 0x358 */ s32 unk_358;
    /* 0x35C */ u32 unk_35C;
    /* 0x360 */ u32 flags_360;
    u8 pad_364[0x1CFC];
    /* 0x2060 */ s32 unk_2060;
} Obj_001250F0;

void func_001234E0(Obj_001250F0 *arg0, s32 arg1);

void func_00124500(Obj_001250F0 *arg0);

void func_00124AE0(Obj_001250F0 *arg0);

void func_00124BC0(Obj_001250F0 *arg0);

void func_00124CD0(Obj_001250F0 *arg0);

void func_00124E10(Obj_001250F0 *arg0);

extern s32 D_0019F300[];

extern s32 D_0019F380[];

typedef union Obj_00125530 {
    /* 0x00 */ u128 q0;
    /* 0x00 */ u64 w0[2];
} Obj_00125530;

void func_00123400(Obj_001249B0 *arg0, s32 arg1, s32 arg2, u128 *arg3);

extern u128 D_0019F810[][2];

f32 cosf(f32);

f32 sinf(f32);

void func_0012C950(Vec *m, Vec *v);

void func_00125350(Obj_00125260 *arg0);

void func_001250F0(Obj_001250F0 *arg0, s32 arg1);

void func_00125260(Obj_00125260 *arg0);

/* Sends the current buffer when it holds anything: clears the ID bits (28-30) of the last
   tag written, flushes the data cache, and starts the transfer on the object's channel. */
void func_00123520(Obj_00123520 *o)
{
    if (o->unk_8->unk_4 != o->unk_8->unk_0) {
        o->unk_8->unk_4[-2] &= ~0x70000000;
        FlushCache(0);
        sceDmaSend(o->unk_0, o->unk_8->unk_0);
    }
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00123590);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00123620);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00123700);

Obj_00123850 *func_00123850(Obj_00123850 *arg0, s16 arg1)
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
void func_00124080(Obj_00124080 *arg0)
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
void func_00124110(Obj_00123520 *o)
{
    u64 v;

    func_00123520(o);
    o->unk_4 = (u8)!o->unk_4;
    o->unk_8 = &o->unk_C[o->unk_4];
    func_00123590(o);
    v = o->unk_368[o->unk_364];
    o->unk_90 = 1;
    o->unk_30 = v | (o->unk_30 & ~0x1FF);
    func_001247B0(o);
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_001241A0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_001242D0);

void func_00124360(Obj_00124360 *arg0, f32 arg1, f32 arg2)
{
    f32 v = -0.5f * (arg2 + arg1);

    arg0->unk_388 = v;
    arg0->unk_398 = -v;
    arg0->unk_350 |= 0x1000;
}

void func_00124390(Obj_00124360 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4)
{
    arg0->unk_380 = 0.5f * arg3;
    arg0->unk_384 = -0.5f * arg4;
    arg0->unk_390 = arg1;
    arg0->unk_394 = arg2;
    arg0->unk_350 |= 0x1000;
}

void func_001243D0(Obj_001243D0 *arg0)
{
    arg0->cursor_500[1] = arg0->cursor_500[0];
    arg0->cursor_504[1] = arg0->cursor_504[0];
    arg0->cursor_508[1] = arg0->cursor_508[0];
    arg0->cursor_50C[1] = arg0->cursor_50C[0];
    arg0->cursor_500 += 1;
    arg0->cursor_504 += 1;
    arg0->cursor_508 += 1;
    arg0->cursor_50C += 1;
}

void func_001244C0(Obj_001244C0 *arg0)
{
    arg0->unk_500 -= 0x50;
    arg0->unk_504 -= 0x50;
    arg0->unk_508 -= 0x50;
    arg0->unk_50C -= 0x50;
    arg0->unk_350 |= 0xF00;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00124500);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_001247B0);

void func_00124900(Obj_001249B0 *arg0)
{
    Obj_00124900 *p;

    p = func_001006F0(0x30);
    func_00123480(arg0, 1, (u64)0x6C038000 << 32, 3, (u128 *)p);
    func_00123480(arg0, 0, (u64)0x14000000 << 32, 0, 0);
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

void func_001249B0(Obj_001249B0 *arg0)
{
    u128 *q;

    q = func_001006F0(0x20);
    func_00123480(arg0, 1, (u64)0x6C028000 << 32, 2, q);
    func_00123480(arg0, 0, (u64)0x14000008 << 32, 0, 0);
    q[0] = arg0->unk_380;
    q[1] = arg0->unk_390;
    arg0->unk_350 &= ~0x1000;
}

void func_00124A50(Obj_001249B0 *arg0)
{
    u128 *q;

    q = func_001006F0(0x40);
    func_00123480(arg0, 1, (u64)0x6C048000 << 32, 4, q);
    func_00123480(arg0, 0, (u64)0x1400000E << 32, 0, 0);
    func_0012C8C0(arg0->unk_50C, q);
    arg0->unk_350 &= ~0x800;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00124AE0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00124BC0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00124CD0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00124E10);

/* Makes two perpendicular vectors at the angle arg3, arg1 and arg2 long, and multiplies both by the
   matrix at 0x4B0. Then sends each sum and difference of the two to func_00125350 with its own pair
   of 0 and 1 at 0x16B0: probably the corners of a textured rectangle. */
void func_00124EC0(Obj_00125260 *o, f32 arg1, f32 arg2, f32 arg3)
{
    Vec across;
    Vec up;

    func_001250F0((Obj_001250F0 *)o, 4);
    inline_00157920(&across, cosf(arg3), sinf(arg3), 0.0f, 0.0f);
    inline_00157920(&up, -across.y, across.x, 0.0f, 0.0f);
    inline_00156B40_4(&across, &across, arg1);
    inline_00156B40_4(&up, &up, arg2);
    func_0012C950(o->unk_4B0, &across);
    func_0012C950(o->unk_4B0, &up);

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

void func_001250F0(Obj_001250F0 *arg0, s32 arg1)
{
    u32 bits;

    arg0->unk_2060 = 0;
    func_001247B0(arg0);
    func_00124500(arg0);
    if (arg0->flags_350 & 0x1000) {
        func_001249B0((Obj_001249B0 *)arg0);
    }
    if (arg0->flags_350 & 0x800) {
        func_00124A50((Obj_001249B0 *)arg0);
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
        func_001234E0(arg0, D_0019F380[arg0->unk_354]);
    }
    bits = arg0->flags_360;
    arg0->unk_35C = arg1
        | (((bits & 0x200) >> 9) << 3)
        | (((bits & 0x100) >> 8) << 5)
        | (((bits & 0x400) >> 10) << 6)
        | (((bits & 0x800) >> 11) << 4);
}

void func_00125260(Obj_00125260 *arg0)
{
    switch (arg0->unk_35C & 7) {
    case 0:
        if (arg0->unk_2060 == 0) {
            return;
        }
        break;
    case 1:
        arg0->unk_2060 = arg0->unk_2060 & ~1;
    case 2:
        if (arg0->unk_2060 < 2) {
            return;
        }
        break;
    case 3:
        arg0->unk_2060 = arg0->unk_2060 - arg0->unk_2060 % 3;
    case 4:
    case 5:
        if (arg0->unk_2060 < 3) {
            return;
        }
        break;
    case 6:
        arg0->unk_2060 = arg0->unk_2060 & ~1;
        if (arg0->unk_2060 < 2) {
            return;
        }
        break;
    }
    func_00125530(arg0, arg0->unk_2060, arg0->unk_2070);
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00123520", func_00125350);

/* Builds a packet of one header quadword followed by arg1 blocks of three quadwords
   copied from arg2. The header is probably a GIF tag for three registers a block (0x412:
   ST, RGBAQ, XYZF2). */
void func_00125530(Obj_001249B0 *arg0, u32 arg1, u128 *arg2)
{
    u32 n;
    Obj_00125530 *pkt;
    u32 i;

    func_00123400(arg0, 0, 2, D_0019F810[arg0->unk_35C]);
    n = arg1 * 3 + 1;
    pkt = func_001006F0((u64)n * 16);
    func_00123480(arg0, 1, ((u64)n << 48) | ((u64)0x6C008000 << 32), n, &pkt->q0);
    func_00123480(arg0, 0, (u64)0x17000000 << 32, 0, 0);
    pkt->w0[0] = (u64)arg1 | 0x8000 | ((u64)((arg0->unk_35C & 7) | 0x250) << 47) | ((u64)0x30000000 << 32);
    pkt->w0[1] = 0x412;
    pkt++;
    for (i = 0; i < arg1; i++) {
        pkt[0].q0 = arg2[0];
        pkt[1].q0 = arg2[1];
        pkt[2].q0 = arg2[2];
        pkt += 3;
        arg2 += 3;
    }
}
