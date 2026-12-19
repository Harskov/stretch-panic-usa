#include "common.h"
#include "game_00/unit_0012DF10.h"
#include "vec.h"

extern "C" {

extern void __dl__FPv(void *p);

int func_0015E070(Vec *, Vec *, Vec *, void *, Vec *);

/* The scale at +0x60 is a float the VU0 block takes whole into vf2's x lane, so it is
   read through its word view. */
typedef union Sub_0015DF60 {
    f32 f0;
    s32 i0;
} Sub_0015DF60;

typedef struct Obj_0015DF00 {
    u8 pad_0[0x20];
    /* 0x20 */ Vec unk_20;
    u8 pad_30[0x10];
    /* 0x40 */ Vec unk_40;
    u8 pad_50[0x10];
    /* 0x60 */ Sub_0015DF60 unk_60;
    u8 pad_64[0x1C];
    /* 0x80 */ Vec unk_80;
} Obj_0015DF00;

int func_0015E340(Obj_0015DF00 *o, Vec *a, Vec *b, void *p);

typedef struct Obj_0015D850 {
    /* 0x00 */ Vec unk_0;
    /* 0x10 */ Vec unk_10;
    u8 pad_20[0x10];
    /* 0x30 */ Vec unk_30;
    u8 pad_40[0x30];
    /* 0x70 */ Vec unk_70;
    u8 pad_80[0x20];
    /* 0xA0 */ Vec unk_A0;
} Obj_0015D850;

class Sub_0015D850 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual s32 m5(Vec *a, Vec *b, Vec *out);
};

extern "C" s32 func_0015D850(Obj_0015D850 *o, Sub_0015D850 **arg1);

void func_0015D510(void) {
}

void func_0015D520(void) {
}

int func_0015D530(void) {
    return 0;
}

void func_0015D540(void) {
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015D510", func_0015D550);

void *func_0015D600(void *p, s16 flags)
{
    if (p != 0) {
        if (flags > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015D510", func_0015D650);

/* Tests the line from 0.75 of unk_30 ahead of unk_70 back to unk_70. On a hit the test leaves
   a plane in unk_A0: unk_0 moves along unk_30 by the distance that puts unk_70 on that plane,
   and the part of unk_10 that points along the plane's normal is taken out of unk_10. */
s32 func_0015D850(Obj_0015D850 *o, Sub_0015D850 **arg1)
{
    Vec start;
    Vec step;
    Vec back;
    f32 t;
    f32 scale;

    func_0012E9A0(&o->unk_70, &o->unk_30, &start, 0.75f);
    scale = -0.75f;
    inline_00156B40_4(&step, &o->unk_30, scale);
    if ((*arg1)->m5(&start, &step, &o->unk_A0) != 0) {
        back.x = -o->unk_30.x;
        back.y = -o->unk_30.y;
        back.z = -o->unk_30.z;
        t = -func_0012E970(&o->unk_A0, &start);
        func_0012E9A0(&o->unk_0, &o->unk_30, &o->unk_0, 0.75f - t / func_0012E950(&o->unk_A0, &back));
        if (func_0012E950(&o->unk_30, &o->unk_A0) > 0.70710677f) {
            func_0012E9E0(&o->unk_10, &o->unk_30, &o->unk_10, func_0012E950(&o->unk_10, &o->unk_30));
        }
        func_0012E9E0(&o->unk_10, &o->unk_A0, &o->unk_10, func_0012E950(&o->unk_10, &o->unk_A0));
        return 1;
    }
    return 0;
}

int func_0015D9C0(Vec *a, void *arg1)
{
    Vec out[3];
    Vec d;
    register Vec *p = a;
    register Vec *q = a + 1;
    register Vec *r = &d;

    asm {
        lqc2 vf1, 0(p)
        lqc2 vf2, 0(q)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(r)
    }
    if (func_0015E070(a, &d, a + 1, arg1, out) != 0) {
        func_0012E9A0(a, &out[1], a, 0.03125f + out[2].x);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015D510", func_0015DA40);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0015D510", func_0015DC70);

/* Scales the vectors at +0x40 and +0x20 by the scalar at +0x60 and passes each to
   func_0015E340 twice, once as it is and once negated; the last call's result is returned. */
u8 func_0015DF00(Obj_0015DF00 *o, void *p)
{
    Vec v;
    register s32 k;
    register Vec *d;
    register Vec *r;

    d = &o->unk_40;
    k = o->unk_60.i0;
    r = &v;
    asm {
        nop
        lqc2 vf1, 0(d)
        qmtc2.ni k, vf2
        vmulx.xyz vf1, vf1, vf2x
        sqc2 vf1, 0(r)
    }
    func_0015E340(o, &o->unk_80, &v, p);
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
    func_0015E340(o, &o->unk_80, &v, p);

    d = &o->unk_20;
    k = o->unk_60.i0;
    r = &v;
    asm {
        nop
        lqc2 vf1, 0(d)
        qmtc2.ni k, vf2
        vmulx.xyz vf1, vf1, vf2x
        sqc2 vf1, 0(r)
    }
    func_0015E340(o, &o->unk_80, &v, p);
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
    return func_0015E340(o, &o->unk_80, &v, p);
}

}
