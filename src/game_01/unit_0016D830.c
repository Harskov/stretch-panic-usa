#include "common.h"

#include "game_01/obj168.h"

#include "game_01/scratchpad.h"

#include "game_00/unit_0012DF10.h"

/* +0x230, +0x240 and +0x250 are copied whole from +0x190..+0x1B0 and then have their
   fourth lane set to 1.0, and +0x270 is cleared lane by lane and then copied whole to
   +0x280, so those fields are reached at two widths: unions. */
typedef struct Obj2F4 {
    u8 unk_00[0x190];
    u128 unk_190;
    u128 unk_1A0;
    u128 unk_1B0;
    u8 unk_1C0[0x70];
    Quad unk_230;
    Quad unk_240;
    Quad unk_250;
    Vec unk_260[1];
    Quad unk_270;
    Quad unk_280;
    u8 unk_290[0x64];
    u8 unk_2F4;
} Obj2F4;

typedef struct Obj130 {
    u8 unk_00[0x10];
    Quad unk_10;
    u8 unk_20[0x10];
    Quad unk_30;
    u8 unk_40[0xE0];
    Quad unk_120;
    f32 unk_130;
} Obj130;

extern void func_0016D9F0(Obj2F4 *o, Vec *arg1);

s32 func_00172A80(s32 arg0);

void func_0016BED0(s32 arg0, f32 arg1, u32 arg2, s32 arg3, s32 arg4);

void func_0016D6B0(Obj168 *arg0);

u8 func_00172890(s32 arg0, Vec *arg1, Vec *arg2, s32 arg3, f32 arg4, s32 *arg5, s32 *arg6, s32 arg7);

void func_0016DC30(Obj168 *arg0);

extern Vec *D_006AF090;

void func_0016D830(Obj2F4 *o, Vec *arg1)
{
    func_0016D9F0(o, arg1);
    o->unk_2F4 = 0;
    o->unk_270.vec0.x = 0.0f;
    o->unk_270.vec0.y = 0.0f;
    o->unk_270.vec0.z = 0.0f;
    o->unk_270.vec0.w = 0.0f;
    o->unk_280 = o->unk_270;
    o->unk_230.unk_0 = o->unk_190;
    o->unk_240.unk_0 = o->unk_1A0;
    o->unk_250.unk_0 = o->unk_1B0;
    o->unk_230.vec0.w = 1.0f;
    o->unk_240.vec0.w = 1.0f;
    o->unk_250.vec0.w = 1.0f;
}

void func_0016D8A0(Obj130 *arg0)
{
    if (func_0012E850(&arg0->unk_10.vec0) >= arg0->unk_130) {
        arg0->unk_10 = arg0->unk_120;
        arg0->unk_30 = *SPR_QUAD;
    }
}

int func_0016D900(void) {
    return 0;
}

/* Returns 2 when the vector test succeeds, 1 for a miss and 0 if no test ran. */
s32 func_0016D910(Obj168 *o)
{
    s32 result;

    result = 0;
    if (o->unk_134 != 0) {
        if (o->unk_164 < o->unk_134) {
            result = 1;
            func_0016DC30(o);
            if (func_0012E850(&o->unk_140.vec0) == 0.0f) {
                o->unk_140 = o->unk_10;
            }
            if (func_00172890(o->unk_110, &o->unk_140.vec0, &o->unk_150.vec0, o->unk_134, o->unk_138,
                              &o->unk_16C, &o->unk_170, o->unk_13C) == 1) {
                result = 2;
            }
            func_0016BED0(o->unk_134, o->unk_138, o->unk_60, o->unk_10C, 2);
        }
        func_0016D6B0(o);
    }
    return result;
}

/* Subtracts arg1 from the second vector D_006AF090 points to, stores the xyz difference
   at +0x260 and sets the fourth lane there to 1.0. */
void func_0016D9F0(Obj2F4 *o, Vec *arg1)
{
    register Vec *p;
    register Vec *a;
    register Vec *b;

    p = o->unk_260;
    a = D_006AF090;
    a++;
    b = arg1;
    asm {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(p)
    }
    o->unk_260[0].w = 1.0f;
}

/* Clamps the float func_0012E950 returns for +0x230 and +0x260 to [-arg1, arg1] and adds it
   to +0x284, then updates +0x270 from +0x250 by arg2. */
void func_0016DA20(Obj2F4 *o, register f32 arg1, f32 arg2) {
    register f32 v;
    register f32 lo;

    v = func_0012E950(&o->unk_230.vec0, o->unk_260);
    lo = -arg1;
    asm {
        min.s v, arg1, v
        nop
        max.s v, lo, v
    }
    o->unk_280.vec0.y += v;
    func_0012E9A0(&o->unk_270.vec0, &o->unk_250.vec0, &o->unk_270.vec0, arg2);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016D830", func_0016DAA0);

/* out = arg1 - arg2 (xyz); the float func_0012E950 returns for +0x230 and out is
   clamped to [-arg4, arg4] with the R5900's min.s/max.s and added to +0x284, then
   +0x270 is updated from +0x250 by arg5 */
void func_0016DB10(Obj2F4 *o, register Vec *arg1, register Vec *arg2, register Vec *arg3, register f32 arg4, f32 arg5) {
    register f32 v;
    register f32 lo;

    asm {
        lqc2 vf1, 0(arg1)
        lqc2 vf2, 0(arg2)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(arg3)
    }
    v = func_0012E950(&o->unk_230.vec0, arg3);
    lo = -arg4;
    asm {
        min.s v, arg4, v
        max.s v, lo, v
    }
    o->unk_280.vec0.y += v;
    func_0012E9A0(&o->unk_270.vec0, &o->unk_250.vec0, &o->unk_270.vec0, arg5);
}

/* The cross product of +0x250 with the vector func_0012E8E0 derives from +0x260 feeds
   +0x280; +0x270 is then stepped from +0x250 by the second factor. */
void func_0016DBA0(Obj2F4 *o, f32 arg1, f32 arg2) {
    Vec v;

    func_0012E8E0((Vec *)o->unk_260, &v);
    {
        register Vec *p = &o->unk_250.vec0;
        register Vec *q = &v;
        asm {
            lqc2 vf1, 0(p)
            lqc2 vf2, 0(q)
            vopmula.xyz ACC, vf1, vf2
            vopmsub.xyz vf3, vf2, vf1
            sqc2 vf3, 0(q)
        }
    }
    func_0012E9A0(&o->unk_280.vec0, &v, &o->unk_280.vec0, arg1);
    func_0012E9A0(&o->unk_270.vec0, &o->unk_250.vec0, &o->unk_270.vec0, arg2);
}

void func_0016DC30(Obj168 *arg0) {
    func_0016DC40(arg0, arg0->unk_134);
}

void func_0016DC40(Obj168 *arg0, s32 arg1) {
    arg0->unk_164 = arg1;
    arg0->unk_168 = func_00172A80(arg1);
    arg0->unk_60 |= 0x04000000;
}

s32 func_0016DC80(Obj168 *arg0) {
    s32 v = arg0->unk_168;
    if (v != 0) {
        arg0->unk_168 = v - 1;
        if (arg0->unk_168 == 0) {
            arg0->unk_60 &= 0xFBFFFFFF;
            arg0->unk_164 = 0;
        }
        return 1;
    }
    return 0;
}

void func_0016DCD0(Obj168 *arg0, Obj168 *arg1) {
    arg0->unk_164 = arg1->unk_164;
    arg0->unk_168 = arg1->unk_168;
}
