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

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015EB70", func_0015EF70);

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
