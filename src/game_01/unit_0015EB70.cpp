#include "common.h"

#include "game_00/unit_0012DF10.h"

extern "C" {

typedef struct Obj_0015ED00 {
    u8 unk_0[0x10];
    /* 0x10 */ Quad unk_10;
    /* 0x20 */ Quad unk_20;
    /* 0x30 */ Quad unk_30;
    u8 pad_40[0x20];
    /* 0x60 */ Vec unk_60;
    /* 0x70 */ Vec unk_70;
} Obj_0015ED00;

typedef struct Obj_0015ECA0 {
    u8 unk_0[0x30];
    /* 0x30 */ Quad unk_30;
    u8 pad_40[0x80];
    /* 0xC0 */ Vec unk_C0;
    u8 pad_D0[0x10];
    /* 0xE0 */ Vec unk_E0;
    /* 0xF0 */ u32 unk_F0;
    u8 pad_F4[0xC];
    /* 0x100 */ u32 unk_100;
} Obj_0015ECA0;

class Sub_00160200 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual s32 m5(Vec *a, Vec *b, Vec *out);
};

void func_0015FEF0(...);

void func_00160200(Obj_0015ECA0 *o, Sub_00160200 **arg1);

typedef struct Obj_0015EF70 {
    u8 pad_0[0x10];
    /* 0x10 */ Quad unk_10;
    /* 0x20 */ Quad unk_20;
    /* 0x30 */ Quad unk_30;
    u8 pad_40[0x20];
    /* 0x60 */ Vec unk_60;
    /* 0x70 */ Quad unk_70;
    /* 0x80 */ Quad unk_80;
    /* 0x90 */ Vec unk_90;
    /* 0xA0 */ Vec unk_A0;
    u8 pad_B0[0x10];
    /* 0xC0 */ Vec unk_C0;
    /* 0xD0 */ Vec unk_D0;
    /* 0xE0 */ Quad unk_E0;
    u8 pad_F0[8];
    /* 0xF8 */ u32 unk_F8;
    u8 pad_FC[4];
    /* 0x100 */ u32 unk_100;
} Obj_0015EF70;

typedef struct Obj_006A6B90 {
    u8 pad_0[0xE0];
    /* 0xE0 */ f32 unk_E0;
    /* 0xE4 */ f32 unk_E4;
    /* 0xE8 */ f32 unk_E8;
    u8 pad_EC[0x44];
    /* 0x130 */ f32 unk_130;
} Obj_006A6B90;

extern Obj_006A6B90 *D_006A6B90;

void func_0015EF70(Obj_0015EF70 *o);

inline void inline_0015EF70(Obj_006A6B90 *p, f32 value)
{
    p->unk_E0 = value;
}

inline void inline_0015EF70_1(Obj_006A6B90 *p, f32 value)
{
    p->unk_E4 = value;
}

inline void inline_0015EF70_2(Obj_006A6B90 *p, f32 value)
{
    p->unk_E8 = value;
}

inline void inline_0015EF70_3(Obj_006A6B90 *p, f32 value)
{
    p->unk_130 = value;
}

/* out = the vector from one point to another (to - from) */
inline void inline_0015EF70_4(register Vec *out, register Vec *from, register Vec *to)
{
    asm {
        lqc2 vf1, 0(to)
        lqc2 vf2, 0(from)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

/* out = a + offset */
inline void inline_0015EF70_5(register Vec *out, register Vec *offset, register Vec *a)
{
    asm {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(offset)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

/* out = the cross product of a and b */
inline void inline_0015EF70_6(register Vec *a, register Vec *b, register Vec *out)
{
    asm {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf3, vf2, vf1
        sqc2 vf3, 0(out)
    }
}

/* multiplies x, y and z of a by scale */
inline void inline_0015EF70_7(register Vec *a, register f32 scale)
{
    asm {
        mfc1 v0, scale
        lqc2 vf1, 0(a)
        qmtc2.ni v0, vf2
        vmulx.xyz vf1, vf1, vf2x
        sqc2 vf1, 0(a)
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015EB70", func_0015EB70);

void func_0015ECA0(Obj_0015ECA0 *o, Sub_00160200 **arg1)
{
    switch (o->unk_F0) {
    case 0:
    case 1:
    case 4:
    case 8:
        func_0015FEF0(o, arg1);
        break;
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
        func_00160200(o, arg1);
        break;
    }
}

void func_0015ED00(Obj_0015ED00 *o)
{
    Quad mid;
    Quad a;
    Quad b;
    Quad c;

    a = o->unk_30;
    b = o->unk_10;
    c = o->unk_20;
    func_0012E9A0(&a.vec0, &b.vec0, &o->unk_70, 0.75f);
    func_0012E9A0(&a.vec0, &b.vec0, &mid.vec0, 0.5f);
    func_0012E9A0(&mid.vec0, &c.vec0, &o->unk_60, -3.0f);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015EB70", func_0015ED90);

/* Moves unk_60 by the vector unk_80, which bits 1 to 3 of unk_100 change, then
   recomputes unk_70 and writes unk_D0 and unk_C0 as unk_70 and unk_60 plus the
   offsets unk_A0 and unk_90. Bit 0 of unk_100 skips the move and reloads unk_80. */
void func_0015EF70(Obj_0015EF70 *o)
{
    Quad diff;
    Quad neg;
    f32 d;
    f32 n;

    switch (o->unk_F8) {
    case 0:
        inline_0015EF70(D_006A6B90, 0.125f);
        inline_0015EF70_1(D_006A6B90, 0.5f);
        inline_0015EF70_2(D_006A6B90, 0.25f);
        inline_0015EF70_3(D_006A6B90, 0.4375f);
        o->unk_F8++;
        break;
    }

    if (~o->unk_100 & 1) {
        inline_0015EF70_4(&diff.vec0, &o->unk_C0, &o->unk_D0);
        inline_0015EF70_6(&o->unk_E0.vec0, &diff.vec0, &diff.vec0);
        func_0012E8A0(&diff.vec0);

        if (o->unk_100 & 4) {
            func_0012E9A0(&o->unk_80.vec0, &diff.vec0, &o->unk_80.vec0, -0.003125f);
        }
        if (o->unk_100 & 8) {
            func_0012E9A0(&o->unk_80.vec0, &diff.vec0, &o->unk_80.vec0, 0.003125f);
        }
        if (o->unk_100 & 2) {
            func_0012E9A0(&o->unk_80.vec0, &o->unk_E0.vec0, &o->unk_80.vec0, 0.0078125f);
        }

        inline_0015EF70_5(&o->unk_60, &o->unk_80.vec0, &o->unk_60);
        func_0012E9E0(&o->unk_80.vec0, &o->unk_80.vec0, &o->unk_80.vec0, 0.03125f);
    } else {
        /* a vector kept in the scratchpad */
        o->unk_80 = *(Quad *)0x70000BE0;
    }

    o->unk_E0 = o->unk_10;
    o->unk_70 = o->unk_30;
    func_0012E9A0(&o->unk_70.vec0, &o->unk_E0.vec0, &o->unk_70.vec0, 0.75f);

    neg = o->unk_20;
    inline_0015EF70_7(&neg.vec0, -1.0f);
    func_0012E9A0(&o->unk_60, &neg.vec0, &o->unk_60, 0.083333336f);

    inline_0015EF70_4(&diff.vec0, &o->unk_60, &o->unk_70.vec0);
    d = func_0012E950(&diff.vec0, &o->unk_E0.vec0);
    func_0012E9A0(&o->unk_60, &o->unk_E0.vec0, &o->unk_60, 0.125f * (0.5f + d));

    inline_0015EF70_4(&diff.vec0, &o->unk_60, &o->unk_70.vec0);
    n = func_0012E8A0(&diff.vec0);
    func_0012E9A0(&o->unk_60, &diff.vec0, &o->unk_60, 0.33333334f * (n - 7.0f));

    inline_0015EF70_5(&o->unk_D0, &o->unk_A0, &o->unk_70.vec0);
    inline_0015EF70_5(&o->unk_C0, &o->unk_90, &o->unk_60);
    func_0012E9E0(&o->unk_A0, &o->unk_A0, &o->unk_A0, 0.03125f);
    func_0012E9E0(&o->unk_90, &o->unk_90, &o->unk_90, 0.03125f);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015EB70", func_0015F260);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015EB70", func_0015F420);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015EB70", func_0015F650);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015EB70", func_0015F7C0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015EB70", func_0015F900);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015EB70", func_0015FAF0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015EB70", func_0015FCD0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015EB70", func_0015FEF0);

void func_00160200(Obj_0015ECA0 *o, Sub_00160200 **arg1)
{
    Quad q;
    Vec delta;
    Vec out;
    Vec r;
    f32 t;
    f32 s;

    q = o->unk_30;
    func_0012E9A0(&q.vec0, &o->unk_E0, &q.vec0, 0.5f);
    {
        register Vec *lhs = &o->unk_C0;
        register Vec *rhs = &q.vec0;
        register Vec *dst = &delta;
        asm {
            lqc2 vf1, 0(lhs)
            lqc2 vf2, 0(rhs)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
    }
    if ((*arg1)->m5(&q.vec0, &delta, &r) != 0) {
        s = func_0012E8E0(&delta, &out);
        t = -func_0012E970(&r, &q.vec0);
        func_0012E9A0(&o->unk_C0, &out, &o->unk_C0, -(s - t / func_0012E950(&r, &out)));
        o->unk_100 |= 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015EB70", func_001602F0);

}
