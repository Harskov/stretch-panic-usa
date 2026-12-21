#include "common.h"
#include "obj_006A6730.h"
#include "game_00/unit_0012C810.h"
#include "game_01/obj_006A6B88.h"
#include "game_00/unit_0012DF10.h"
#include "game_00/unit_0013DE70.h"
#include "game_00/unit_00132690.h"
#include "game_00/unit_0013BD60.h"

typedef struct Elem_0014ECF0 {
    /* 0x00 */ Quad unk_0;
    /* 0x10 */ Quad unk_10;
    /* 0x20 */ Quad unk_20;
    /* 0x30 */ Quad unk_30;
    /* 0x40 */ Quad unk_40;
} Elem_0014ECF0;

/* One object: func_00150D00 sets it up through func_00150330 and func_0014ECF0, and
   func_0014F6C0 passes it to func_0014ED70 and func_00150C30. */
typedef struct Obj_0014ED70 {
    /* 0x00 */ s32 *unk_0;
    u8 pad_4[0xC];
    /* 0x10 */ Vec unk_10;
    u8 pad_20[0x10];
    /* 0x30 */ u128 unk_30;
    u8 pad_40[0x50];
    /* 0x90 */ Quad unk_90;
    /* 0xA0 */ Quad unk_A0;
    /* 0xB0 */ f32 unk_B0;
    u8 pad_B4[4];
    /* 0xB8 */ f32 unk_B8;
    u8 pad_BC[0x88];
    /* 0x144 */ Obj_00132690 *unk_144;
    /* 0x148 */ void *unk_148;
    /* 0x14C */ s32 unk_14C;
    /* 0x150 */ s32 unk_150;
    u8 pad_154[0xC];
    /* 0x160 */ Elem_006A6730 unk_160;
    /* 0x1B0 */ u128 unk_1B0;
    /* 0x1C0 */ u128 unk_1C0;
    /* 0x1D0 */ u128 unk_1D0;
    /* 0x1E0 */ Elem_006A6730 unk_1E0;
    u8 pad_230[0x80];
    /* 0x2B0 */ u128 unk_2B0;
    /* 0x2C0 */ Elem_006A6730 unk_2C0;
    /* 0x310 */ Vec unk_310;
    u8 pad_320[0x58];
    /* 0x378 */ s32 flags;
    u8 pad_37C[0x18];
    /* 0x394 */ s32 unk_394;
    u8 pad_398[8];
    /* 0x3A0 */ u128 unk_3A0;
    /* 0x3B0 */ u128 unk_3B0;
    u8 pad_3C0[4];
    /* 0x3C4 */ s32 unk_3C4;
    u8 pad_3C8[8];
    /* 0x3D0 */ s32 unk_3D0;
    u8 pad_3D4[0x2C];
    /* 0x400 */ Vec unk_400;
    u8 pad_410[0x134];
    /* 0x544 */ s32 unk_544;
    u8 pad_548[0x28];
    /* 0x570 */ s32 unk_570;
    /* 0x574 */ f32 counter_574;
    u8 pad_578[8];
    /* 0x580 */ Quad unk_580;
    /* 0x590 */ Vec unk_590;
    /* 0x5A0 */ Elem_0014ECF0 unk_5A0;
} Obj_0014ED70;

void func_0014FFD0(Obj_0014ED70 *arg0);

void func_0014EE90();

extern s32 D_0069C8E0;

void func_001319D0();

void func_00150660();

extern s32 D_006AF098;

void func_001318C0();

void func_00150330();

extern s32 D_006AF0A0[];

extern s32 D_006AF0A4[];

extern s32 D_006AF4A0;

void func_0012EE90(Vec *a, Vec *b, Vec *out, f32 t);

void func_0012EDF0(Vec *a, Vec *b, f32 t);

typedef struct Obj_0014EC30 {
    u8 pad_0[0x10];
    /* 0x10 */ Vec unk_10;
    u8 pad_20[0x1A0];
    /* 0x1C0 */ Vec unk_1C0;
    /* 0x1D0 */ Vec unk_1D0;
} Obj_0014EC30;

extern Elem_0014ECF0 *D_00567F80;

extern Elem_0014ECF0 D_005A52F0;

extern Quad D_005A5300;

void func_001502A0(Obj_0014ED70 *arg0, s32 arg1);

void func_00152160();

typedef struct Obj_0014F3D0 {
    u8 pad_0[0x10];
    /* 0x10 */ Quad unk_10;
    u8 pad_20[0x10];
    /* 0x30 */ Quad unk_30;
    u8 pad_40[0x20];
    /* 0x60 */ s32 unk_60;
    u8 pad_64[0x14C];
    /* 0x1B0 */ Quad unk_1B0;
    /* 0x1C0 */ Quad unk_1C0;
    /* 0x1D0 */ Quad unk_1D0;
    u8 pad_1E0[0x184];
    /* 0x364 */ s32 unk_364;
    u8 pad_368[0x10];
    /* 0x378 */ s32 unk_378;
    u8 pad_37C[0x134];
    /* 0x4B0 */ Quad unk_4B0;
    /* 0x4C0 */ Quad unk_4C0;
    /* 0x4D0 */ f32 unk_4D0;
    u8 pad_4D4[0x68];
    /* 0x53C */ f32 unk_53C;
    u8 pad_540[4];
    /* 0x544 */ s32 unk_544;
    u8 pad_548[8];
    /* 0x550 */ s32 unk_550;
    /* 0x554 */ s32 unk_554;
} Obj_0014F3D0;

/* The block func_0014F3D0 passes to func_0015D650. */
typedef struct Sub_0014F3D0 {
    /* 0x00 */ Quad unk_0;
    /* 0x10 */ Quad unk_10;
    /* 0x20 */ Quad unk_20;
    /* 0x30 */ Quad unk_30;
    /* 0x40 */ Quad unk_40;
    /* 0x50 */ s32 unk_50;
} Sub_0014F3D0;

/* The block func_0015D650 fills for func_0014F3D0. */
typedef struct Sub_0014F3D0_2 {
    /* 0x00 */ Quad unk_0;
    /* 0x10 */ Quad unk_10;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    u8 pad_28[8];
    /* 0x30 */ Quad unk_30;
    /* 0x40 */ Quad unk_40;
    /* 0x50 */ Vec unk_50;
} Sub_0014F3D0_2;

void func_0015D650(s32 arg0, Sub_0014F3D0 *arg1, s32 arg2, Sub_0014F3D0_2 *arg3);

void func_00152400(s32 arg0, s32 arg1);

void func_0015ECA0(s32 arg0, s32 arg1);

void func_0014EB90(void *arg0, Vec *in, register Vec *out)
{
    Vec dir;
    register Vec *d;
    register f32 s;
    f32 len;

    len = func_0012E8E0(in, &dir);
    if (len < 0.083333336f) {
        s = 0.083333336f;
        d = &dir;
        asm {
            mfc1 v0, s
            lqc2 vf1, 0(d)
            qmtc2.ni v0, vf2
            vmulx.xyz vf1, vf1, vf2x
            sqc2 vf1, 0(out)
        }
    } else if (len > 0.16666667f) {
        s = 0.16666667f;
        d = &dir;
        asm {
            mfc1 v0, s
            lqc2 vf1, 0(d)
            qmtc2.ni v0, vf2
            vmulx.xyz vf1, vf1, vf2x
            sqc2 vf1, 0(out)
        }
    }
}

void func_0014EC30(Obj_0014EC30 *o, Vec *out, f32 t)
{
    Quad d;
    register Vec *v;
    register Vec *p;
    register Vec *w;

    d = D_006A6B88->unk_140;
    p = &d.vec0;
    v = &o->unk_10;
    asm {
        lqc2 vf1, 0(p)
        lqc2 vf2, 0(v)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(p)
    }
    func_0012E9E0(&d.vec0, &o->unk_1C0, &d.vec0, func_0012E950(&d.vec0, &o->unk_1C0));
    func_0012E8A0(&d.vec0);
    w = &o->unk_1D0;
    p = &d.vec0;
    asm {
        lqc2 vf1, 0(p)
        lqc2 vf2, 0(w)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(p)
        lqc2 vf1, 0(w)
        lqc2 vf2, 0(p)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf3, vf2, vf1
        sqc2 vf3, 0(p)
    }
    func_0012E9A0(out, &d.vec0, out, t);
}

void func_0014ECF0(Obj_0014ED70 *arg0)
{
    arg0->unk_570 = 0;
    arg0->counter_574 = 0.0f;
    arg0->unk_580 = D_005A5300;
    arg0->unk_590.x = 1.0f;
    arg0->unk_590.y = 0.1f;
    arg0->unk_590.z = 0.1f;
    arg0->unk_590.w = 1.0f;
    arg0->unk_5A0 = D_005A52F0;
    D_00567F80 = &arg0->unk_5A0;
}

/* A three-state ramp: state 0 waits for unk_B8 to pass 75, state 1 raises
   counter_574 by 1/16 up to 1, state 2 lowers it to 0; the value then weights the
   blend of the vectors at 0x580 and 0x590, probably a fade in and out. */
void func_0014ED70(Obj_0014ED70 *arg0)
{
    switch (arg0->unk_570) {
    case 0:
        if (arg0->unk_B8 > 75.0f)
            arg0->unk_570++;
        break;
    case 1:
        arg0->counter_574 += 0.0625f;
        if (arg0->counter_574 > 1.0f) {
            arg0->counter_574 = 1.0f;
            arg0->unk_570++;
        }
        break;
    case 2:
        arg0->counter_574 -= 0.0625f;
        if (arg0->counter_574 < 0.0f) {
            arg0->counter_574 = 0.0f;
            arg0->unk_570--;
        }
        break;
    }
    func_0012EE90(&arg0->unk_580.vec0, &arg0->unk_590, &arg0->unk_5A0.unk_10.vec0, arg0->counter_574);
    arg0->unk_5A0.unk_0.unk_0 = arg0->unk_5A0.unk_10.unk_0;
    func_0012EDF0(&arg0->unk_5A0.unk_10.vec0, &arg0->unk_5A0.unk_30.vec0, 0.5f);
}

/* Adds arg1 to the counter at D_006AF098, kept within 0..99, then calls
   func_0013DFD0 with 5 for a rise or 4 for a fall. Nothing happens when the
   counter is already at its limit in the direction of the change. */
void func_0014EE90(s32 arg0, s32 arg1)
{
    if (D_006AF098 >= 99 && arg1 > 0)
        return;
    if (D_006AF098 <= 0 && arg1 < 0)
        return;

    D_006AF098 += arg1;
    if (D_006AF098 > 99)
        D_006AF098 = 99;
    if (D_006AF098 < 0)
        D_006AF098 = 0;

    if (arg1 > 0) {
        func_0013DFD0(-1, *D_006A6D10, 5, 0x3FFF, 0, 0);
    } else if (arg1 < 0) {
        func_0013DFD0(-1, *D_006A6D10, 4, 0x3FFF, 0, 0);
    }
}

void func_0014EF80(s32 arg0)
{
    s32 first;
    s32 second;

    first = D_006AF0A0[D_006AF4A0 * 2];
    if (first != 0) {
        func_0014EE90(arg0, first);
        D_006AF0A0[D_006AF4A0 * 2] = 0;
    }
    second = D_006AF0A4[D_006AF4A0 * 2];
    if (second != 0) {
        func_0014EE90(arg0, second);
        D_006AF0A4[D_006AF4A0 * 2] = 0;
    }
    D_006AF4A0 += 1;
    if (D_006AF4A0 >= 0x80) {
        D_006AF4A0 = 0;
    }
}

void func_0014F060(Obj_0014ED70 *arg0, Vec *arg1) {
    arg0->unk_3A0 = arg0->unk_2B0;
    arg0->unk_3B0 = arg0->unk_30;
    if (arg0->flags & 2) {
        arg0->unk_3C4 = arg0->unk_150;
        arg0->unk_3D0 = 2;
    } else {
        arg0->unk_3C4 = arg0->unk_14C;
        arg0->unk_3D0 = 0;
    }
    *arg1 = arg0->unk_400;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0014EB90", func_0014F0D0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0014EB90", func_0014F280);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0014EB90", func_0014F320);

/* Copies five quads of the object into a block for func_0015D650, copies two result
   quads back, and sets bits of the word at +0x60 for each bit the call returns. */
s32 func_0014F3D0(Obj_0014F3D0 *o, s32 arg1)
{
    Sub_0014F3D0 in;
    Sub_0014F3D0_2 out;

    in.unk_0 = o->unk_10;
    in.unk_10 = o->unk_30;
    in.unk_20 = o->unk_1B0;
    in.unk_30 = o->unk_1C0;
    in.unk_40 = o->unk_1D0;
    in.unk_50 = 0;
    if (o->unk_364 == 3 || o->unk_364 == 4) {
        in.unk_50 |= 1;
    }
    if (o->unk_364 == 0x15) {
        in.unk_50 |= 2;
    }
    func_0015D650(o->unk_554, &in, arg1, &out);
    o->unk_10 = out.unk_0;
    o->unk_30 = out.unk_10;
    if (out.unk_20 & 1) {
        o->unk_60 |= 0x2000000;
    }
    if (out.unk_20 & 4) {
        o->unk_60 |= 2;
        o->unk_53C = func_0012E950(&o->unk_1C0.vec0, &out.unk_50);
    }
    if (out.unk_20 & 0x10) {
        o->unk_60 |= 4;
        o->unk_4B0 = out.unk_30;
        o->unk_4C0 = out.unk_40;
        o->unk_4D0 = out.unk_24;
    }
    if (out.unk_20 & 0x20) {
        o->unk_60 |= 0x10;
    }
    if (o->unk_378 & 8) {
        func_00152400(o->unk_544, arg1);
    }
    func_0015ECA0(o->unk_550, arg1);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0014EB90", func_0014F590);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0014EB90", func_0014F6C0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0014EB90", func_0014FFD0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0014EB90", func_001502A0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0014EB90", func_00150330);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0014EB90", func_00150660);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0014EB90", func_00150760);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0014EB90", func_001509A0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0014EB90", func_00150B90);

/* Probably rebuilds the block at 0x160 from the vector at 0x10 and the block at 0x1E0, and keeps
   copies of it. When flag 0x4 is set, func_0012DBA0 turns the copy at 0x2C0 by the vector at 0x310. */
void func_00150C30(Obj_0014ED70 *arg0)
{
    func_0012D430(&arg0->unk_160);
    func_0012D450(&arg0->unk_160, arg0->unk_10.x, arg0->unk_10.y, arg0->unk_10.z);
    func_0012C8F0(&arg0->unk_160, &arg0->unk_1E0);
    arg0->unk_1B0 = arg0->unk_160.unk_0.q0[0];
    arg0->unk_1C0 = arg0->unk_160.unk_0.q0[1];
    arg0->unk_1D0 = arg0->unk_160.unk_0.q0[2];
    arg0->unk_2C0 = arg0->unk_160;
    if (arg0->flags & 4) {
        func_0012DBA0(&arg0->unk_2C0, arg0->unk_310.x, arg0->unk_310.y, arg0->unk_310.z);
    }
    arg0->unk_394 = 0;
    func_00132780(arg0->unk_144, &arg0->unk_2C0, arg0->unk_148, arg0);
}

/* Probably a constructor: the base initialiser runs first, then the table pointer at +0x0
   is set, the two quads and the float are copied in, and the object is returned. */
// !FAKE: probably a constructor whose this the compiler keeps in a stack slot and reloads before every use; volatile on the parameter keeps those reloads in C
Obj_0014ED70 *func_00150D00(Obj_0014ED70 *volatile arg0, Quad *arg1, Quad *arg2, f32 arg3)
{
    func_001318C0(arg0, 4, 0);
    arg0->unk_0 = &D_0069C8E0;
    arg0->unk_90 = *arg1;
    arg0->unk_A0 = *arg2;
    arg0->unk_B0 = arg3;
    func_00150330(arg0);
    return arg0;
}

s32 **func_00150D90(s32 **arg0, s16 arg1)
{
    if (arg0 != 0) {
        *arg0 = &D_0069C8E0;
        func_00150660(arg0);
        func_001319D0(arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0014EB90", func_00150E00);

void func_00151060(Obj_0014ED70 *arg0) {
    func_0014FFD0(arg0);
}

void func_00151070(Obj_0014ED70 *arg0, s32 arg1) {
    switch (arg0->unk_394) {
    case 0:
        func_001502A0(arg0, arg1);
        break;
    case 1:
        func_00152160(arg0->unk_544, arg1);
        break;
    }
}
