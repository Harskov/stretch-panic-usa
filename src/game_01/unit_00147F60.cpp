#include "common.h"
#include "game_01/obj_006A6988.h"
#include "game_00/unit_0013DE70.h"
#include "game_00/unit_0013BD60.h"

class Obj_00149518 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3(f32, f32, f32);
};

typedef struct Obj_0014954C {
    /* 0x000 */ u8 pad_0[0x2E4];
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ s32 unk_2E8;
} Obj_0014954C;

typedef struct Obj_00149598 {
    /* 0x00 */ s32 unk_0;
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ s32 unk_8;
    /* 0x0C */ s32 unk_C;
    /* 0x10 */ u8 pad_10[0x8];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x24];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 pad_50[0x8];
    /* 0x58 */ f32 unk_58;
} Obj_00149598;

typedef struct Obj_00149580 {
    /* 0x00 */ u8 pad_0[0x60];
    /* 0x60 */ Obj_00149598 *unk_60;
} Obj_00149580;

typedef struct Obj_001494C0 {
    /* 0x000 */ u8 pad_0[0x30];
    /* 0x030 */ Vec unk_30;
    /* 0x040 */ u8 pad_40[0x20];
    /* 0x060 */ s32 flags;
    /* 0x064 */ u8 pad_64[0x54];
    /* 0x0B8 */ f32 unk_B8;
    /* 0x0BC */ u8 pad_BC[0x8C];
    /* 0x148 */ Obj_00149518 *unk_148;
    /* 0x14C */ u8 pad_14C[0x74];
    /* 0x1C0 */ Vec unk_1C0;
    /* 0x1D0 */ Vec unk_1D0;
    /* 0x1E0 */ u8 pad_1E0[0x180];
    /* 0x360 */ u8 unk_360;
    /* 0x361 */ u8 pad_361[0x3];
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ u8 pad_368[0x4];
    /* 0x36C */ s32 unk_36C;
    /* 0x370 */ s32 unk_370;
    /* 0x374 */ u8 pad_374[0x4];
    /* 0x378 */ s32 unk_378;
    /* 0x37C */ u8 pad_37C[0x8];
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ u8 pad_388[0x4];
    /* 0x38C */ f32 unk_38C;
    /* 0x390 */ u8 unk_390;
    /* 0x391 */ u8 pad_391[0x87];
    /* 0x418 */ u8 unk_418;
    /* 0x419 */ u8 pad_419[0x7];
    /* 0x420 */ Vec unk_420;
    /* 0x430 */ u8 pad_430[0x40];
    /* 0x470 */ s32 counter;
    /* 0x474 */ u8 pad_474[0xD0];
    /* 0x544 */ Obj_0014954C *unk_544;
    /* 0x548 */ u8 pad_548[0x10];
    /* 0x558 */ s32 unk_558;
    /* 0x55C */ u8 pad_55C[0x10];
    /* 0x56C */ Obj_00149580 *unk_56C;
} Obj_001494C0;

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_00147F60);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_00148220);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_00148890);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_00148DB0);

extern "C" {
extern s32 D_00555DC0[];
s32 func_0014E120(Obj_001494C0 *);
void func_0014DDF0(Obj_001494C0 *);
void func_001494C0(Obj_001494C0 *o);
}

/* Steps the state at 0x370 (state 0 sets up once and advances), then picks the
   value at 0x364 from the flag word at 0x60 unless func_0014E120 reports otherwise. */
void func_001494C0(Obj_001494C0 *o)
{
    Obj_00149580 *sub;
    s32 flags;

    switch (o->unk_370) {
    case 0:
        o->unk_378 |= 0x19;
        o->unk_378 &= ~6;
        o->unk_148->m3(0.5f, 0.5f, 0.5f);
        o->unk_384 = 4;
        o->unk_38C = 0.5f;
        o->unk_390 = 1;
        o->unk_544->unk_2E4 |= 2;
        o->unk_360 = 0;
        if (D_00555DC0[o->counter & 7] != -1) {
            o->unk_56C->unk_60->unk_58 = 0.8f;
            sub = o->unk_56C;
            sub->unk_60->unk_40 = func_0013DF50(sub->unk_60->unk_40, D_006A6D10[1],
                                                D_00555DC0[o->counter & 7], sub->unk_60->unk_44,
                                                sub->unk_60->unk_4C, sub->unk_60->unk_48);
        }
        o->counter++;
        o->unk_370++;
        break;
    case 1:
        if (o->flags & 1)
            o->unk_364 = o->unk_36C;
        break;
    }

    if (func_0014E120(o) != 0)
        return;

    flags = o->flags;
    if (flags & 8) {
        o->unk_364 = 0x12;
        return;
    }
    if (flags & 0x20) {
        o->unk_364 = 0x13;
        return;
    }
    if (!(flags & 2))
        o->unk_364 = 0xA;
    func_0014DDF0(o);
    if (o->unk_B8 >= 100.0f)
        o->unk_364 = 0x14;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_001496C0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_00149B50);

extern "C" {
extern u8 D_006A69D8;
void func_0012AA10(f32, void *, s32);
void func_0012E9A0(Vec *, Vec *, Vec *, f32);
void func_0016BE80(s32, s32);
void func_0014A220(Obj_001494C0 *o, Vec *arg1);
}

/* Steps the state at 0x370 as func_001494C0 does: state 0 sets up once, moves the
   vector at arg1 and advances; then sets the value at 0x364 from the flag word at 0x60. */
void func_0014A220(Obj_001494C0 *o, Vec *arg1)
{
    Obj_00149580 *sub;
    s32 flags;
    f32 scale;

    switch (o->unk_370) {
    case 0:
        o->unk_378 |= 1;
        o->unk_378 &= ~0x1E;
        scale = 0.0625f;
        o->unk_148->m3(scale, scale, scale);
        o->unk_384 = 0xE;
        o->unk_38C = 0.75f;
        o->unk_390 = 1;
        func_0016BE80(o->unk_558, 0x40);
        if (o->unk_418 != 0) {
            register Vec *dst = arg1;
            register Vec *src = &o->unk_420;

            asm {
                lqc2 vf1, 0(dst)
                lqc2 vf2, 0(src)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(dst)
            }
        } else {
            func_0012E9A0(arg1, &o->unk_1D0, arg1, -0.125f);
        }
        o->unk_56C->unk_60->unk_18 = 1.0f;
        sub = o->unk_56C;
        sub->unk_60->unk_0 = func_0013DF50(sub->unk_60->unk_0, D_006A6D10[1], 0xF,
                                           sub->unk_60->unk_4, sub->unk_60->unk_C,
                                           sub->unk_60->unk_8);
        o->unk_56C->unk_60->unk_58 = 0.8f;
        sub = o->unk_56C;
        sub->unk_60->unk_40 = func_0013DF50(sub->unk_60->unk_40, D_006A6D10[1], 0x16,
                                            sub->unk_60->unk_44, sub->unk_60->unk_4C,
                                            sub->unk_60->unk_48);
        if (D_006A69D8 != 0)
            func_0012AA10(0.8f, &D_006A6988->unk_4, 0x20);
        o->unk_370++;
    case 1:
        if (o->flags & 1)
            o->unk_364 = 0;
        break;
    }

    o->unk_544->unk_2E4 |= 4;

    flags = o->flags;
    if (flags & 8) {
        o->unk_364 = 0x12;
        return;
    }
    if (flags & 0x20) {
        o->unk_364 = 0x13;
        return;
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_0014A420);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_0014A620);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_0014AA80);

extern "C" {
f32 func_0012E950(Vec *, Vec *);
void func_0012E9A0(Vec *, Vec *, Vec *, f32);
void func_0014DDF0(Obj_001494C0 *);
void func_0014AC30(Obj_001494C0 *o, Vec *arg1);
}

/* Steps the state at 0x370 (state 0 halves the vector at 0x30 and moves the vectors at
   0x1C0 and 0x1D0 toward arg1), then picks the value at 0x364 from the flag words at
   0x60 and in the object at 0x544, or calls func_0014DDF0. */
void func_0014AC30(Obj_001494C0 *o, Vec *arg1)
{
    Obj_00149580 *sub;
    s32 flags;

    switch (o->unk_370) {
    case 0:
        o->unk_378 |= 0x19;
        o->unk_378 &= ~4;
        o->flags &= ~0x02000002;
        o->unk_148->m3(0.25f, 0.25f, 0.25f);
        o->unk_384 = 0x14;
        o->unk_38C = 1.0f;
        o->unk_390 = 1;
        {
            register f32 scale = 0.5f;
            register Vec *v = &o->unk_30;
            asm {
                mfc1 v0, scale
                lqc2 vf1, 0(v)
                qmtc2.ni v0, vf2
                vmulx.xyz vf1, vf1, vf2x
                sqc2 vf1, 0(v)
            }
        }
        func_0012E9A0(arg1, &o->unk_1C0, arg1, 1.0f / 12.0f);
        func_0012E9A0(arg1, &o->unk_1D0, arg1, 0.03125f);
        o->unk_56C->unk_60->unk_18 = 0.75f;
        sub = o->unk_56C;
        sub->unk_60->unk_0 = func_0013DF50(sub->unk_60->unk_0, D_006A6D10[1], 0,
                                           sub->unk_60->unk_4, sub->unk_60->unk_C,
                                           sub->unk_60->unk_8);
        o->unk_370++;
        break;
    case 1:
        if (func_0012E950(&o->unk_1C0, &o->unk_30) < 0.0f)
            o->unk_364 = 0xA;
        else if (o->flags & 2)
            o->unk_364 = 0;
        break;
    }

    flags = o->flags;
    if (flags & 8) {
        o->unk_364 = 0x12;
        return;
    }
    if (flags & 0x20) {
        o->unk_364 = 0x13;
        return;
    }
    flags = o->unk_544->unk_2E8;
    if (flags & 0x10) {
        o->unk_364 = 6;
        return;
    }
    if (flags & 8) {
        o->unk_364 = 5;
        return;
    }
    func_0014DDF0(o);
}
