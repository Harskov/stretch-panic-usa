#include "common.h"
#include "obj_006A6730.h"
#include "game_00/unit_0012C810.h"

#include "game_00/unit_0012DF10.h"

#include "game_01/obj2F8.h"
#include "mw_runtime.h"

void func_0016FBE0();

void func_0016E5A0();

void func_0012EA20(Vec *, f32, f32);

f32 func_0012E920(Vec *a);

void func_0012DD20(Elem_006A6730 *arg0, Vec *arg1);

/* the two quads an Obj_0069C480 copies from its source */
typedef struct Sub_0069C480 {
    /* 0x00 */ u128 unk_0;
    /* 0x10 */ u128 unk_10;
} Sub_0069C480;

/* The 0x40-byte object whose first word points to the table D_0069C480. */
typedef struct Obj_0069C480 {
    /* 0x00 */ void **unk_0;
    /* 0x04 */ s32 unk_4;
    u8 pad_8[0x8];
    /* 0x10 */ Sub_0069C480 unk_10;
    /* 0x30 */ Sub_0069C480 *unk_30;
} Obj_0069C480;

typedef struct Elem_0016E790 {
    /* 0x00 */ f32 unk_0;
    /* 0x04 */ Sub_0069C480 *unk_4;
} Elem_0016E790;

typedef struct Elem_0016E790_EC {
    u8 pad_0[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ Obj_0069C480 *unk_24;
    /* 0x28 */ u8 unk_28;
    u8 pad_29[0x7];
} Elem_0016E790_EC;

typedef struct Elem_0016E790_F0 {
    /* 0x00 */ s32 unk_0;
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ s32 unk_8;
    /* 0x0C */ s32 unk_C;
} Elem_0016E790_F0;

typedef struct Sub_0016E790 {
    /* 0x00 */ s32 unk_0;
    /* 0x04 */ Elem_0016E790_EC *unk_4;
    /* 0x08 */ Elem_0016E790_F0 *unk_8;
    /* 0x0C */ s32 unk_C;
} Sub_0016E790;

typedef struct Obj_0016E790 {
    u8 pad_0[0x50];
    /* 0x050 */ f32 unk_50;
    u8 pad_54[0x94];
    /* 0x0E8 */ s32 unk_E8;
    /* 0x0EC */ Elem_0016E790_EC *unk_EC;
    /* 0x0F0 */ Elem_0016E790_F0 *unk_F0;
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ Sub_0016E790 *unk_F8;
    /* 0x0FC */ Quad *unk_FC;
    /* 0x100 */ Quad *unk_100;
    /* 0x104 */ Quad *unk_104;
} Obj_0016E790;

extern void *D_0069C300[];

extern void *D_0069C480[];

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

/* Sets the unk_E8 entries of each array and creates one object per entry from the pairs at arg1,
   then copies the count, the two array pointers and unk_F4 to the block at +0xF8. */
void func_0016E790(Obj_0016E790 *arg0, Elem_0016E790 *arg1) {
    s32 i;
    Obj_0069C480 *obj;
    Sub_0069C480 *src;

    for (i = 0; i != arg0->unk_E8; i++) {
        /* 0x70000BE0 is a quad in the scratchpad */
        arg0->unk_FC[i] = *(Quad *)0x70000BE0;
        arg0->unk_100[i] = *(Quad *)0x70000BE0;
        arg0->unk_104[i] = *(Quad *)0x70000BE0;
        arg0->unk_EC[i].unk_20 = arg0->unk_50 * arg1[i].unk_0;

        obj = __nw__FUi(sizeof(Obj_0069C480));
        if (obj != 0) {
            src = arg1[i].unk_4;
            /* two tables in turn, probably a base class's and then the object's own */
            obj->unk_0 = D_0069C300;
            obj->unk_0 = D_0069C480;
            obj->unk_30 = src;
            obj->unk_4 = 0;
            obj->unk_10 = *obj->unk_30;
        }
        arg0->unk_EC[i].unk_24 = obj;
        arg0->unk_EC[i].unk_28 = 1;

        arg0->unk_F0[i].unk_0 = 0;
        arg0->unk_F0[i].unk_4 = 1;
        arg0->unk_F0[i].unk_8 = 0x3F800000; /* the bits of 1.0f */
        arg0->unk_F0[i].unk_C = 2;
    }

    arg0->unk_F8->unk_0 = arg0->unk_E8;
    arg0->unk_F8->unk_4 = arg0->unk_EC;
    arg0->unk_F8->unk_8 = arg0->unk_F0;
    arg0->unk_F8->unk_C = arg0->unk_F4;
}
