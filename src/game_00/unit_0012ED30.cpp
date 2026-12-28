#include "common.h"
#include "game_00/unit_0012C810.h"
#include "game_00/unit_0012DF10.h"

extern "C" {

typedef struct Obj_0012EEC0 {
    u8 pad_0[0x10];
    Vec unk_10;
    u8 pad_20[4];
    /* 0x24 */ f32 unk_24;
    u8 pad_28[8];
    Vec *unk_30;
} Obj_0012EEC0;

typedef struct Elem_0012F440 {
    /* 0x00 */ Vec unk_0;
    /* 0x10 */ Vec unk_10;
    /* 0x20 */ Vec unk_20;
    /* 0x30 */ Vec unk_30;
} Elem_0012F440;

typedef struct Obj_0012ED30 {
    /* 0x00 */ s32 count;
    Elem_0012F440 *unk_4;
} Obj_0012ED30;

typedef struct Obj_0012F440 {
    u8 pad_0[8];
    Obj_0012ED30 *unk_8;
    /* 0x0C */ s32 count;
    /* 0x10 */ Elem_0012F440 *unk_10;
} Obj_0012F440;

class Sub_0012F730 {
public:
    virtual void m0();
    virtual s32 m1();
    s32 unk_4;
};

typedef struct Obj_0012F730 {
    u8 pad_0[0xC];
    Vec unk_C;
} Obj_0012F730;

extern void (*D_001A0A90[])(Vec *, s32);

extern "C" void func_0012F730(Obj_0012F730 *a, Sub_0012F730 *b);

class Sub_0012F790 {
public:
    virtual void m0();
    virtual s32 m1();
    s32 unk_4;
};

struct Obj_0012F790 {
    u8 pad_0[0xC];
    Vec unk_C;
};

extern void (*D_001A0AA0[])(Vec *, s32, s32, s32);

extern "C" void func_0012F790(Obj_0012F790 *arg0, Sub_0012F790 *arg1, s32 arg2, s32 arg3);

class Sub_0012F0B0 {
public:
    virtual void m0();
    virtual s32 m1();
    s32 unk_4;
};

typedef void (*Handler_0012F0B0)(Vec *, s32);

extern Handler_0012F0B0 D_001A0A70[];

extern "C" void func_0012F0B0(Obj_0012EEC0 *a, Sub_0012F0B0 *b);

class Obj_0012F110 {
public:
    virtual void m0();
    virtual s32 m1();
    s32 unk_4;
};

typedef void (*Handler_0012F110)(Vec *, s32, s32, s32);

extern Handler_0012F110 D_001A0A80[];

extern "C" void func_0012F110(Obj_0012EEC0 *a, Obj_0012F110 *o, s32 b, s32 c);

/* out = the vector from one point to another (to - from) */
static inline void inline_0012F300(register Vec *out, register Vec *to, register Vec *from)
{
    asm {
        lqc2 vf1, 0(to)
        lqc2 vf2, 0(from)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

/* out = the cross product of lhs and rhs */
static inline void inline_0012F300_2(register Vec *out, register Vec *lhs, register Vec *rhs)
{
    asm {
        lqc2 vf1, 0(lhs)
        lqc2 vf2, 0(rhs)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf3, vf2, vf1
        sqc2 vf3, 0(out)
    }
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0012ED30", func_0012ED30);

void func_0012EDF0(register Vec *in, register Vec *out, register f32 s)
{
    asm {
        mfc1 v0, s
        lqc2 vf1, 0(in)
        qmtc2.ni v0, vf2
        vmulx.xyzw vf1, vf1, vf2x
        sqc2 vf1, 0(out)
    }
}

void func_0012EE10(register Vec *a, register Vec *b, register Vec *out)
{
    asm {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyzw vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

void func_0012EE30(register Vec *a, register Vec *b, register Vec *out, register f32 s)
{
    asm {
        mfc1 v0, s
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        qmtc2.ni v0, vf3
        vmulx.xyzw vf2, vf2, vf3x
        vadd.xyzw vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

void func_0012EE50(register Vec *a, register Vec *b, register Vec *out)
{
    asm {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyzw vf1, vf1, vf2
        vnop
        vnop
        sqc2 vf1, 0(out)
    }
}

void func_0012EE70(register Vec *a, register Vec *b, register Vec *out, register f32 s)
{
    asm {
        mfc1 v0, s
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        qmtc2.ni v0, vf3
        vmulx.xyzw vf2, vf2, vf3x
        vsub.xyzw vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

void func_0012EE90(register Vec *a, register Vec *b, register Vec *out, register f32 t)
{
    asm {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyzw vf4, vf2, vf1
        .set noreorder
        mfc1 v0, t
        qmtc2.ni v0, vf3
        .set reorder
        vmulx.xyzw vf4, vf4, vf3x
        vadd.xyzw vf1, vf1, vf4
        sqc2 vf1, 0(out)
    }
}

void func_0012EEC0(Obj_0012EEC0 *a, Vec *b)
{
    func_0012CA60(b, a->unk_30, &a->unk_10);
}

void func_0012EEE0(Vec *a, Vec *b)
{
    func_0012CA30(b, a + 1);
}

bool func_0012EEF0(Obj_0012EEC0 *a, Vec *b)
{
    return func_0012E870(b, &a->unk_10) <= a->unk_24;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0012ED30", func_0012EF40);

void func_0012F0B0(Obj_0012EEC0 *a, Sub_0012F0B0 *b)
{
    s32 idx = b->unk_4;
    s32 r = b->m1();
    D_001A0A70[idx](&a->unk_10, r);
}

void func_0012F110(Obj_0012EEC0 *a, Obj_0012F110 *o, s32 b, s32 c)
{
    s32 kind = o->unk_4;
    D_001A0A80[kind](&a->unk_10, o->m1(), b, c);
}

/* Probably rebuilds each element's plane: its three points are passed through b, the
   cross product of the two differences from the first point goes to unk_0, and unk_0.w
   takes the negated result of func_0012E950 on the first point. */
void func_0012F190(Obj_0012F440 *a, Vec *b)
{
    s32 i;
    Vec d1;
    Vec d2;
    register Vec *pd1;
    register Vec *pd2;
    register Vec *q1;
    register Vec *q2;
    register Vec *p;

    for (i = 0; i < a->count; i++) {
        func_0012CA60(b, &a->unk_8->unk_4[i].unk_10, &a->unk_10[i].unk_10);
        func_0012CA60(b, &a->unk_8->unk_4[i].unk_20, &a->unk_10[i].unk_20);
        func_0012CA60(b, &a->unk_8->unk_4[i].unk_30, &a->unk_10[i].unk_30);

        pd1 = &d1;
        q1 = &a->unk_10[i].unk_10;
        p = &a->unk_10[i].unk_20;
        asm {
            lqc2 vf1, 0(p)
            lqc2 vf2, 0(q1)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(pd1)
        }

        pd2 = &d2;
        q2 = &a->unk_10[i].unk_10;
        p = &a->unk_10[i].unk_30;
        asm {
            lqc2 vf1, 0(p)
            lqc2 vf2, 0(q2)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(pd2)
        }

        p = &a->unk_10[i].unk_0;
        asm {
            lqc2 vf1, 0(pd1)
            lqc2 vf2, 0(pd2)
            vopmula.xyz ACC, vf1, vf2
            vopmsub.xyz vf3, vf2, vf1
            sqc2 vf3, 0(p)
        }

        func_0012E8A0(&a->unk_10[i].unk_0);
        a->unk_10[i].unk_0.w = -func_0012E950(&a->unk_10[i].unk_10, &a->unk_10[i].unk_0);
    }
}

/* Passes each element's three points through b with func_0012CA30, then writes the plane through
   them to unk_0: the cross product of two sides, passed to func_0012E8A0, and in w the negated
   result of func_0012E950 for the first point and that vector. */
void func_0012F300(Obj_0012F440 *a, Vec *b)
{
    s32 i;
    Vec diff1;
    Vec diff2;

    for (i = 0; i < a->count; i++) {
        func_0012CA30(b, &a->unk_10[i].unk_10);
        func_0012CA30(b, &a->unk_10[i].unk_20);
        func_0012CA30(b, &a->unk_10[i].unk_30);
        inline_0012F300(&diff1, &a->unk_10[i].unk_20, &a->unk_10[i].unk_10);
        inline_0012F300(&diff2, &a->unk_10[i].unk_30, &a->unk_10[i].unk_10);
        inline_0012F300_2(&a->unk_10[i].unk_0, &diff1, &diff2);
        func_0012E8A0(&a->unk_10[i].unk_0);
        a->unk_10[i].unk_0.w = -func_0012E950(&a->unk_10[i].unk_10, &a->unk_10[i].unk_0);
    }
}

s32 func_0012F440(Obj_0012F440 *a, Vec *b)
{
    s32 i;

    for (i = 0; i < a->unk_8->count; i++) {
        if (!(func_0012E970(b, &a->unk_8->unk_4[i].unk_0) <= 0.0f)) {
            return 0;
        }
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0012ED30", func_0012F4E0);

void func_0012F730(Obj_0012F730 *a, Sub_0012F730 *b)
{
    s32 i = b->unk_4;

    D_001A0A90[i](&a->unk_C, b->m1());
}

void func_0012F790(Obj_0012F790 *arg0, Sub_0012F790 *arg1, s32 arg2, s32 arg3)
{
    s32 i = arg1->unk_4;

    D_001A0AA0[i](&arg0->unk_C, arg1->m1(), arg2, arg3);
}

}
