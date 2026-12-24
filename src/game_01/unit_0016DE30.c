#include "common.h"
#include "obj_006A6730.h"
#include "game_00/unit_0012C810.h"

#include "game_00/unit_0012DF10.h"

#include "game_01/obj2F8.h"

void func_0016FBE0();

void func_0016E5A0();

void func_0012EA20(Vec *, f32, f32);

f32 func_0012E920(Vec *a);

void func_0012DD20(Elem_006A6730 *arg0, Vec *arg1);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016DE30", func_0016DE30);

/* scales +0x2D0 by minus the float func_0012E920 returns for it, takes the outer
   product of +0x240 with that, and passes the result on to func_0012E9A0 */
void func_0016DF60(Obj2F8 *arg0, f32 arg1)
{
    Vec v;

    {
        register f32 s;
        register Vec *d;
        register Vec *o;
        register Vec *e;

        s = -1.0f * func_0012E920(&arg0->unk_2D0);
        d = &arg0->unk_2D0;
        o = &v;
        asm {
            mfc1 v0, s
            lqc2 vf1, 0(d)
            qmtc2.ni v0, vf2
            vmulx.xyz vf1, vf1, vf2x
            sqc2 vf1, 0(o)
        }
        e = &arg0->unk_240;
        asm {
            lqc2 vf1, 0(e)
            lqc2 vf2, 0(o)
            vopmula.xyz ACC, vf1, vf2
            vopmsub.xyz vf3, vf2, vf1
            sqc2 vf3, 0(o)
        }
    }
    func_0012E9A0(&arg0->unk_280, &v, &arg0->unk_280, arg1);
}

void func_0016DFF0(Obj2F8 *arg0, f32 arg1)
{
    func_0012E9A0(&arg0->unk_270, &arg0->unk_30, &arg0->unk_30, arg1);
    {
        register Vec *e;
        register Vec *d;

        d = &arg0->unk_10.vec0;
        e = &arg0->unk_30;
        asm {
            lqc2 vf1, 0(d)
            lqc2 vf2, 0(e)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(d)
        }
    }
}

void func_0016E040(Obj2F8 *arg0, f32 arg1)
{
    arg0->unk_270.w = 0.0f;
    func_0012CA30(arg0->unk_190.unk_0.v0, &arg0->unk_270);
    func_0012E9A0(&arg0->unk_270, &arg0->unk_30, &arg0->unk_30, arg1);
    {
        register Vec *e;
        register Vec *d;

        d = &arg0->unk_10.vec0;
        e = &arg0->unk_30;
        asm {
            lqc2 vf1, 0(d)
            lqc2 vf2, 0(e)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(d)
        }
    }
}

void func_0016E0B0(Obj2F8 *arg0, f32 arg1)
{
    func_0012E9A0(&arg0->unk_280, &arg0->unk_40, &arg0->unk_40, arg1);
    {
        register Vec *d;
        register Vec *e;

        d = &arg0->unk_20;
        e = &arg0->unk_40;
        asm {
            lqc2 vf1, 0(d)
            lqc2 vf2, 0(e)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(d)
        }
    }
    func_0012EA20(&arg0->unk_20, 6.2831855f, 0.31830987f);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016DE30", func_0016E120);

void func_0016E270(Obj2F8 *arg0, f32 scale, f32 arg2)
{
    {
        register Vec *a = &arg0->unk_270;
        register f32 s = scale;

        asm {
            mfc1 v0, s
            lqc2 vf1, 0(a)
            qmtc2.ni v0, vf2
            vmulx.xyz vf1, vf1, vf2x
            sqc2 vf1, 0(a)
        }
    }
    func_0012E9A0(&arg0->unk_270, &arg0->unk_30, &arg0->unk_30, arg2);
    {
        register Vec *e;
        register Vec *d;

        d = &arg0->unk_10.vec0;
        e = &arg0->unk_30;
        asm {
            lqc2 vf1, 0(d)
            lqc2 vf2, 0(e)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(d)
        }
    }
}

// Scales the vector at +0x280 by scale, updates the vector at +0x40 with it and then with the block
// at +0x1E0, and adds the vector at +0x40 to the one at +0x20.
void func_0016E2D0(Obj2F8 *arg0, f32 scale, f32 arg2)
{
    {
        register Vec *a = &arg0->unk_280;
        register f32 s = scale;

        asm {
            mfc1 v0, s
            lqc2 vf1, 0(a)
            qmtc2.ni v0, vf2
            vmulx.xyz vf1, vf1, vf2x
            sqc2 vf1, 0(a)
        }
    }
    func_0012E9A0(&arg0->unk_280, &arg0->unk_40, &arg0->unk_40, arg2);
    func_0012DD20(&arg0->unk_1E0, &arg0->unk_40);
    {
        register Vec *e;
        register Vec *d;

        d = &arg0->unk_20;
        e = &arg0->unk_40;
        asm {
            lqc2 vf1, 0(d)
            lqc2 vf2, 0(e)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(d)
        }
    }
}

void func_0016E340(Obj2F8 *arg0)
{
    func_0012D430(&arg0->unk_190);
    func_0012D450(&arg0->unk_190, arg0->unk_10.vec0.x, arg0->unk_10.vec0.y, arg0->unk_10.vec0.z);
    func_0012C8F0(&arg0->unk_190, &arg0->unk_1E0);
}

void func_0016E390(int arg0, int arg1, int arg2) {
    func_0016FBE0(arg1, arg2);
}

/* Builds the matrix at +0x190 from the vectors at +0x10 and +0x20, pushes a copy of it
   onto the current stack of D_006A6730 around the call to func_0016E5A0, then pops it. */
void func_0016E3A0(Obj2F8 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    func_0012D430(&arg0->unk_190);
    func_0012D450(&arg0->unk_190, arg0->unk_10.vec0.x, arg0->unk_10.vec0.y, arg0->unk_10.vec0.z);
    func_0012DBA0(&arg0->unk_190, arg0->unk_20.x, arg0->unk_20.y, arg0->unk_20.z);

    inline_0013E530(D_006A6730, &arg0->unk_190);

    func_0016E5A0(arg0, arg1, arg2, arg3);

    inline_0013E530_2(D_006A6730);
}

void func_0016E4D0(Obj2F8 *arg0, Elem_006A6730 *arg1, s32 arg2, Sub2F8_D4 *arg3, s32 arg4)
{
    inline_0013E530(D_006A6730, arg1);
    func_0016E5A0(arg0, arg2, arg3, arg4);
    inline_0013E530_2(D_006A6730);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016DE30", func_0016E5A0);

void func_0016E740(Obj2F8 *arg0) {
    arg0->unk_2F8 = arg0->unk_64;
    arg0->unk_2FC = arg0->unk_68;
}

void func_0016E760(Obj2F8 *arg0) {
    arg0->unk_64 = arg0->unk_2F8;
    arg0->unk_68 = arg0->unk_2FC;
}

void func_0016E780(void) {
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016DE30", func_0016E790);
