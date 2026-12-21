#include "common.h"
#include "obj_006A6730.h"
#include "game_00/unit_0012C810.h"
#include "vec.h"
#include "game_00/obj_006A6700.h"
#include "types.h"
#include "game_00/unit_0012DF10.h"
#include "game_01/obj_006A6B80.h"

extern "C" {

extern s32 D_0069D020;

void func_00172DA0(...);

void func_00176530(s32 **, s32, f32);

extern s32 D_0069CFC0;

void func_00175970(s32 **, s32, s32, f32);

typedef struct Elem_001758D8 {
    /* 0x00 */ u128 unk_0;
    /* 0x10 */ u128 unk_10;
    /* 0x20 */ u128 unk_20;
    /* 0x30 */ u128 unk_30;
    /* 0x40 */ u128 unk_40;
} Elem_001758D8;

typedef struct Sub_001758CC {
    /* 0x00 */ u8 pad_0[0x10];
    /* 0x10 */ Elem_001758D8 **unk_10;
} Sub_001758CC;

typedef struct Obj_00175860 {
    /* 0x00 */ s32 *unk_0;
    /* 0x04 */ u8 pad_4[0x4C];
    /* 0x50 */ Sub_001758CC *unk_50;
    /* 0x54 */ u8 pad_54[0x7C];
    /* 0xD0 */ Elem_001758D8 *unk_D0;
    /* 0xD4 */ u8 pad_D4[0xC];
    /* 0xE0 */ Elem_001758D8 unk_E0;
} Obj_00175860;

typedef struct Obj_00175C90 {
    /* 0x00 */ u8 pad_0[0x50];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 pad_58[0x8];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 pad_64[0x1C];
    /* 0x80 */ Elem_006A6730 unk_80;
} Obj_00175C90;

typedef struct Obj_00176200 {
    /* 0x00 */ u8 pad_0[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x3C];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ f32 unk_60;
} Obj_00176200;

extern Vec D_006B3890;

extern Vec D_006B38A0;

class Sub_00175C00 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
};

typedef struct Obj_00175C00 {
    u8 pad_0[0x50];
    /* 0x50 */ Sub_00175C00 *unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    u8 pad_68[0x18];
    /* 0x80 */ Elem_006A6730 unk_80;
} Obj_00175C00;


extern "C" void func_00121B10(s32, f32);

extern "C" s32 func_00175C00(Obj_00175C00 *o);

extern s32 D_0069CFF0;

class Sub_00176050 {
public:
    virtual ~Sub_00176050();
};

struct Obj_00176050 {
    s32 *unk_0;
    u8 unk_4[0x4C];
    Sub_00176050 *unk_50;
};

extern "C" void __dl__FPv(void *);

extern "C" void func_00172E80(Obj_00176050 *, int);

extern "C" Obj_00176050 *func_00176050(Obj_00176050 *arg0, short arg1);

typedef struct Obj_001760D0 {
    /* 0x00 */ u8 pad_0[0x10];
    /* 0x10 */ Vec unk_10;
    /* 0x20 */ Vec unk_20;
    /* 0x30 */ u8 pad_30[0x24];
    /* 0x54 */ s32 counter;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 pad_64[0xC];
    /* 0x70 */ Vec unk_70;
} Obj_001760D0;

extern "C" s32 func_001760D0(Obj_001760D0 *arg0);

typedef struct Obj_00175650 {
    /* 0x00 */ u8 pad_0[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x3C];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
} Obj_00175650;

extern "C" void func_00123F50(Vec *v, f32 x, f32 y, f32 z, f32 w);

extern "C" void func_00175650(Obj_00175650 *o);

class Sub_001763A0 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3(Elem_006A6730 *);
};

typedef struct Obj_001763A0 {
    /* 0x00 */ u8 pad_0[0x10];
    /* 0x10 */ Vec unk_10;
    /* 0x20 */ Vec unk_20;
    /* 0x30 */ u8 pad_30[0x20];
    /* 0x50 */ Sub_001763A0 *unk_50;
} Obj_001763A0;

class Sub_001763A0_2 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual s32 m7(Sub_001763A0 *, Vec *, Vec *);
};

extern "C" void func_001763A0(Obj_001763A0 *o, Sub_001763A0_2 **arg1);

/* scales the vectors D_006B3890 and D_006B38A0 by the float at +0x58, then sends two
   vertices: the point at +0x10 plus the sum of the scaled vectors, and the point minus it */
void func_00175650(Obj_00175650 *o)
{
    Vec a;
    Vec b;
    f32 w;
    f32 z;
    f32 y;
    f32 x;

    inline_00156B40_4(&a, &D_006B3890, o->unk_58);
    inline_00156B40_4(&b, &D_006B38A0, o->unk_58);
    func_001250F0(D_006A6730, 6);
    w = o->unk_6C;
    z = o->unk_68;
    y = o->unk_64;
    x = o->unk_60;
    func_00123F50(&D_006A6730->unk_1690.vec0, x, y, z, w);
    inline_00156B40(D_006A6730, 0.0f, 1.0f);
    inline_00156B40_2(D_006A6730, o->unk_10 + (a.x + b.x), o->unk_14 + (a.y + b.y), o->unk_18 + (a.z + b.z));
    inline_00156B40(D_006A6730, 1.0f, 0.0f);
    inline_00156B40_2(D_006A6730, o->unk_10 + (-a.x - b.x), o->unk_14 + (-a.y - b.y), o->unk_18 + (-a.z - b.z));
    func_00125260(D_006A6730);
}

s32 **func_001757E0(s32 **volatile arg0, s32 arg1, s32 arg2, f32 arg3)
{
    // !FAKE: probably a C++ constructor whose `this` lives in a stack slot and is returned; the volatile parameter forces that spill in C
    func_00172DA0(arg0, 0x5B, 0);
    *arg0 = &D_0069CFC0;
    func_00175970(arg0, arg1, arg2, arg3);
    return arg0;
}

/* probably a constructor: the base part and its table, then a private copy of the
   block the object at +0x50 points through, which is redirected to that copy */
Obj_00175860 *func_00175860(Obj_00175860 *volatile arg0, s32 arg1, s32 arg2, f32 arg3, u128 *arg4, u128 *arg5)
{
    Obj_00175860 *p;

    // !FAKE: probably a C++ constructor keeping `this` in a stack slot and returning it; the volatile parameter forces that spill in C, and the copy into p reads it once per statement as the constructor's `this` is reloaded
    func_00172DA0(arg0, 0x5B, 0);
    arg0->unk_0 = &D_0069CFC0;
    func_00175970((s32 **)arg0, arg1, arg2, arg3);
    p = arg0;
    p->unk_E0 = **p->unk_50->unk_10;
    p = arg0;
    p->unk_D0 = &p->unk_E0;
    p = arg0;
    p->unk_50->unk_10 = &p->unk_D0;
    p = arg0;
    p->unk_E0.unk_0 = *arg4;
    p = arg0;
    p->unk_E0.unk_10 = *arg4;
    p = arg0;
    p->unk_E0.unk_30 = *arg5;
    return arg0;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00175650", func_00175970);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00175650", func_00175B60);

s32 func_00175C00(Obj_00175C00 *o)
{
    s32 r;

    o->unk_50->m2();
    func_0012D9E0(&o->unk_80, o->unk_58);
    o->unk_58 *= 0.98f;
    func_00121B10(o->unk_54, o->unk_5C);
    r = 1;
    o->unk_60 += o->unk_64;
    if (o->unk_60 <= 0.0f)
        r = 0;
    return r;
}

/* pushes the object's 0x50-byte block onto the stack of D_006A6730 that unk_378 selects,
   calls func_00127040 with the three words func_00121C10 returns, then pops the block */
void func_00175C90(Obj_00175C90 *arg0)
{
    f32 f;
    Obj_006A6700 *v;

    f = arg0->unk_60;
    func_00127840(D_006A6730, 0, 1, 2, 1, f);
    inline_0013E530(D_006A6730, &arg0->unk_80);
    v = func_00121C10(arg0->unk_54);
    func_00127040(D_006A6730, arg0->unk_50, v->unk_0, v->unk_4, 0, v->unk_8);
    inline_0013E530_2(D_006A6730);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00175650", func_00175DA0);

void func_00175EF0(void) {
    func_00127BA0(D_006A6730);
    func_00127BA0(D_006A6730);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00175650", func_00175F20);

Obj_00176050 *func_00176050(Obj_00176050 *arg0, short arg1) {
    if (arg0 != 0) {
        arg0->unk_0 = &D_0069CFF0;
        delete arg0->unk_50;
        func_00172E80(arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* probably a per-frame step: unk_20 is adjusted from the flattened offset between
   unk_10 and unk_70 and from the object at D_006A6B80, added into unk_10 and damped;
   the result is 0 once unk_58 has fallen to 1/256 */
s32 func_001760D0(Obj_001760D0 *arg0)
{
    register Vec *a;
    register Vec *b;
    register Vec *out;
    Vec v;

    b = &arg0->unk_10;
    a = &arg0->unk_70;
    out = &v;
    asm {
        lqc2 vf1, 0(b)
        lqc2 vf2, 0(a)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
    v.y = 0.0f;
    func_0012E9A0(&arg0->unk_20, &v, &arg0->unk_20, 0.02f / func_0012E820(&v));
    func_0012E9A0(&arg0->unk_20, &D_006A6B80->m11(&arg0->unk_10)->vec0, &arg0->unk_20, -0.02f);

    inline_0015A4A0(&arg0->unk_10, &arg0->unk_20);
    inline_00156B40_4(&arg0->unk_20, &arg0->unk_20, 0.75f);

    arg0->counter++;
    arg0->unk_60 *= 1.045f;
    arg0->unk_58 += arg0->unk_5C;
    if (arg0->unk_58 <= 0.00390625f)
        return 0;
    return 1;
}

/* Sends two points: the position at +0x10 plus, then minus, the sum of the two global
   vectors, each scaled by half of +0x60. */
void func_00176200(Obj_00176200 *arg0)
{
    Vec a;
    Vec b;

    inline_00156B40_4(&a, &D_006B3890, 0.5f * arg0->unk_60);
    inline_00156B40_4(&b, &D_006B38A0, 0.5f * arg0->unk_60);

    func_001250F0(D_006A6730, 6);
    inline_00156B40_3(D_006A6730, 0.5f, 0.5f, 0.5f, arg0->unk_58);

    inline_00156B40(D_006A6730, 0.0f, 1.0f);
    inline_00156B40_2(D_006A6730, arg0->unk_10 + (a.x + b.x), arg0->unk_14 + (a.y + b.y),
                      arg0->unk_18 + (a.z + b.z));

    inline_00156B40(D_006A6730, 1.0f, 0.0f);
    inline_00156B40_2(D_006A6730, arg0->unk_10 + (-a.x - b.x), arg0->unk_14 + (-a.y - b.y),
                      arg0->unk_18 + (-a.z - b.z));

    func_00125260(D_006A6730);
}

/* Sends a translation to the point at +0x10 to the object at +0x50. While the object arg1 holds
   returns nonzero from its slot at +0x24 (at most four times), moves +0x10 and +0x20 along the
   vector that slot fills and sends the translation again; probably a push out of a collision. */
void func_001763A0(Obj_001763A0 *o, Sub_001763A0_2 **arg1)
{
    Elem_006A6730 m;
    Vec v;
    s32 i;

    func_0012D430(&m);
    func_0012D450(&m, o->unk_10.x, o->unk_10.y, o->unk_10.z);
    o->unk_50->m3(&m);

    for (i = 0; i < 4 && (*arg1)->m7(o->unk_50, &o->unk_20, &v); i++) {
        func_0012E9A0(&o->unk_10, &v, &o->unk_10, 0.25f - func_0012E970(&o->unk_10, &v));
        func_0012E9A0(&o->unk_20, &v, &o->unk_20, -func_0012E950(&o->unk_20, &v));

        func_0012D430(&m);
        func_0012D450(&m, o->unk_10.x, o->unk_10.y, o->unk_10.z);
        o->unk_50->m3(&m);
    }
}

s32 **func_001764C0(s32 **arg0, s32 arg1, f32 arg2) {
    // !FAKE: the original is probably a C++ constructor whose `this` lives in a stack slot and is returned; volatile forces that spill in C
    s32 **volatile self = arg0;

    func_00172DA0(self, 0x5E, 0);
    *self = &D_0069D020;
    func_00176530(self, arg1, arg2);
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00175650", func_00176530);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00175650", func_00176690);

}
