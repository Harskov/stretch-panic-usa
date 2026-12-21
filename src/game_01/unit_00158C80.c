#include "common.h"
#include "game_00/unit_0012DF10.h"
#include "game_01/obj_006A6988.h"
#include "game_01/obj1F0.h"
#include "game_01/actorC4.h"
#include "game_01/scratchpad.h"
#include "game_01/unit_00157CC0.h"

void func_00159E20(Obj1F0 *arg0, ObjCC *arg1);

extern s32 func_00131B30(Obj1F0 *arg0, void *arg1, f32 *arg2, ObjC8 *arg3, void *arg4);

extern s32 D_005CFC30;

extern s32 D_0069C510;

void func_0012AF20();

void * __nw__FUi(u32);

typedef struct Obj3B0 {
    void *unk_0;
    u8 unk_4[0x24];
    void *unk_28;
    u8 unk_2C[4];
    u8 unk_30[0x380];
} Obj3B0;

typedef struct Obj_00159E80 {
    u8 unk_0[0xB0];
    Obj3B0 *unk_B0;
} Obj_00159E80;

/* the object whose quadword at +0x10 is passed to func_0016B960 and copied whole */
typedef struct Obj_00159520 {
    u8 unk_00[0x10];
    /* 0x10 */ Quad unk_10;
} Obj_00159520;

extern u8 D_006A69D8;

void func_0012AA10(f32, void *, s32);

void func_0016B960(Quad *arg0, f32 arg1);

s32 func_00159920(Obj1F0 *arg0, ObjCC *arg1);

s32 func_00159B10(Obj1F0 *arg0, ObjCC *arg1);

s32 func_00159BF0(Obj1F0 *arg0, ObjCC *arg1);

s32 func_00159860(Obj1F0 *arg0, ObjC8 *arg1);

void func_00159820(Obj1F0 *arg0, ObjCC *arg1);

typedef struct Obj_00159430 {
    u8 unk_0[0x30];
    /* 0x030 */ Vec unk_30;
    u8 unk_40[0xE0];
    /* 0x120 */ Vec unk_120;
    /* 0x130 */ Vec unk_130;
    u8 unk_140[0x60];
    /* 0x1A0 */ Vec unk_1A0;
} Obj_00159430;

void func_0012EA00(Vec *arg0, Vec *arg1, Vec *arg2, f32 arg3);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00158C80", func_00158C80);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00158C80", func_00158FD0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00158C80", func_001591C0);

void *func_00159330(Obj1F0 *o) {
    return &o->unk_1E0;
}

void func_00159340(Obj1F0 *arg0, ObjCC *arg1)
{
    switch (arg1->unk_C0) {
    case 0:
        func_00159820(arg0, arg1);
        break;
    }
}

/* the same dispatch on the owner's state at +0xC0 as func_00159400, passing on the
   handler's result; an unhandled state gives 0. func_00159860 reads the
   pointer at +0xC4 of the second object, func_00159E20 the one at +0xC8 */
s32 func_00159370(Obj1F0 *arg0, ObjCC *arg1)
{
    switch (arg1->unk_C0) {
    case 0:
        return func_00159860(arg0, (ObjC8 *)arg1);
    case 6:
        return func_00159920(arg0, arg1);
    case 3:
        return func_00159B10(arg0, arg1);
    case 5:
        return func_00159BF0(arg0, arg1);
    }
    return 0;
}

void func_00159400(Obj1F0 *arg0, ObjCC *arg1)
{
    switch (arg1->unk_C0) {
    case 0:
        func_00159E20(arg0, arg1);
        break;
    }
}

/* crosses the vector at +0x120 with what func_0012EA00 gives and passes the result to
   func_0012E9A0 with pi/64; then crosses the vector at +0x130 with the difference of
   func_0012E9E0's result and +0x130, and passes that with pi/512 */
void func_00159430(Obj_00159430 *o, Vec *arg1)
{
    Vec cross;
    Vec out;

    func_0012EA00(&o->unk_1A0, &o->unk_120, &cross, -1.0f);
    {
        register Vec *vec120 = &o->unk_120;
        register Vec *crossFirst = &cross;

        asm {
            lqc2 vf1, 0(vec120)
            lqc2 vf2, 0(crossFirst)
            vopmula.xyz ACC, vf1, vf2
            vopmsub.xyz vf3, vf2, vf1
            sqc2 vf3, 0(crossFirst)
        }
        /* 0.049087385f is pi/64 */
        func_0012E9A0(arg1, crossFirst, arg1, 0.049087385f);
    }
    func_0012E9E0(&o->unk_30, &o->unk_1A0, &out, func_0012E950(&o->unk_30, &o->unk_1A0));
    func_0012E8A0(&out);
    {
        register Vec *vec130 = &o->unk_130;
        register Vec *outVec = &out;
        register Vec *crossSecond = &cross;

        asm {
            lqc2 vf1, 0(outVec)
            lqc2 vf2, 0(vec130)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(crossSecond)
            lqc2 vf1, 0(vec130)
            lqc2 vf2, 0(crossSecond)
            vopmula.xyz ACC, vf1, vf2
            vopmsub.xyz vf3, vf2, vf1
            sqc2 vf3, 0(crossSecond)
        }
        /* 0.0061359233f is pi/512 */
        func_0012E9A0(arg1, crossSecond, arg1, 0.0061359233f);
    }
}

/* fills a parameter block from the scratchpad quadword at 0x70000BE0, then refills it from
   the object's quadword at +0x10 and hands it to the 0x60-byte object operator new returns */
void func_00159520(Obj_00159520 *arg0)
{
    Sub_001584D0 params;
    void *obj;

    params.unk_0 = *SPR_QUAD;
    params.unk_10 = 10.0f;
    params.unk_14 = 1.0f;
    params.unk_18 = 0.25f;
    params.unk_1C = 0;
    params.unk_20 = 2;
    params.unk_24 = 0x40;
    if (D_006A69D8 != 0) {
        func_0012AA10(0.7f, &D_006A6988->unk_4, 8);
    }
    func_0016B960(&arg0->unk_10, 1.0f);
    params.unk_0 = arg0->unk_10;
    params.unk_10 = 6.0f;
    params.unk_14 = 1.0f;
    params.unk_1C = 0;
    params.unk_20 = 0x12;
    params.unk_24 = 0x78;
    if ((obj = __nw__FUi(0x60)) != 0) {
        func_001584D0(obj, &params);
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00158C80", func_00159650);

void func_00159820(Obj1F0 *arg0, ObjCC *arg1)
{
    arg0->unk_230 = arg0->unk_10;
    arg0->unk_240 = arg0->unk_30;
    arg1->unk_00 = arg0->unk_290;
}

// registers: out = the f32 func_00131B30 writes through its third argument
s32 func_00159860(Obj1F0 *arg0, ObjC8 *arg1)
{
    f32 out;

    arg0->unk_230 = arg0->unk_10;
    arg0->unk_240 = arg0->unk_30;
    if (func_00131B30(arg0, &arg0->unk_290, &out, arg1, arg1->unk_80) != 0) {
        if (arg0->unk_1D0 != 0) {
            arg0->unk_60 |= 0x80000;
        } else if (arg1->unk_C4->unk_54 == 4) {
            arg0->unk_60 |= 0x80000;
        }
        arg0->unk_10 = arg0->unk_230;
        arg0->unk_30 = arg0->unk_240;
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00158C80", func_00159920);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00158C80", func_00159B10);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00158C80", func_00159BF0);

void func_00159E20(Obj1F0 *arg0, ObjCC *arg1) {
    if (arg0->unk_1D0 != 0) {
        arg0->unk_60 |= 0x80000;
    } else if (arg1->unk_C8->unk_54 == 4) {
        arg0->unk_60 |= 0x80000;
    }
    arg0->unk_10 = arg0->unk_230;
    arg0->unk_30 = arg0->unk_240;
}

void func_00159E80(Obj_00159E80 *arg0)
{
    Obj3B0 *p;

    if ((p = __nw__FUi(0x3B0)) != 0) {
        func_0012AF20(p, &D_005CFC30);
        p->unk_0 = &D_0069C510;
        p->unk_28 = &p->unk_30;
    }
    arg0->unk_B0 = p;
}
