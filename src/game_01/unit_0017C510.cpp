#include "common.h"
#include "game_00/unit_0012DF10.h"
#include "obj_006A6730.h"
#include "game_01/obj2F8.h"
#include "vec.h"
#include "game_01/obj_006A6B80.h"

extern "C" {

typedef struct Obj_0017C7A0 {
    /* 0x000 */ s32 *unk_0;
    /* 0x004 */ u8 pad_4[0x168];
    /* 0x16C */ f32 unk_16C;
} Obj_0017C7A0;

extern s32 D_0069D320;

void func_0017B170(...);

void func_0017B7A0(...);

void __dl__FPv(void *);

extern s32 D_0069D390;

void func_00172E80(...);

extern s32 D_0069D3C0;

extern s32 D_0069D3F0;

extern s32 D_0069D420;

typedef struct Elem_0017CAB0 {
    /* 0x00 */ Vec unk_0;
    /* 0x10 */ Vec unk_10;
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ f32 unk_2C;
} Elem_0017CAB0;

typedef struct Obj_0017CAB0 {
    /* 0x0000 */ u8 pad_0[0x50];
    /* 0x0050 */ s32 unk_50;
    /* 0x0054 */ u8 pad_54[0xC];
    /* 0x0060 */ Elem_0017CAB0 unk_60[256];
    /* 0x3060 */ f32 unk_3060;
    /* 0x3064 */ s32 unk_3064;
    /* 0x3068 */ f32 unk_3068;
    /* 0x306C */ f32 unk_306C;
    /* 0x3070 */ f32 unk_3070;
    /* 0x3074 */ u8 pad_3074[0xC];
    /* 0x3080 */ f32 unk_3080;
    /* 0x3084 */ f32 unk_3084;
    /* 0x3088 */ f32 unk_3088;
    /* 0x308C */ u8 pad_308C[0x4];
    /* 0x3090 */ s32 unk_3090;
} Obj_0017CAB0;

void func_0012D5E0(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);

s32 func_0016FA80(s32);

void func_0017A5B0(Obj2F8 *arg0);

void func_0017A640(Obj2F8 *arg0);

void func_0017A950(Obj2F8 *arg0);

typedef struct Obj_0017D0A0 {
    /* 0x000 */ u8 pad_0[0x10];
    /* 0x010 */ Vec unk_10;
    /* 0x020 */ Vec unk_20;
    /* 0x030 */ u8 pad_30[0x20];
    /* 0x050 */ u8 unk_50[0x50];
    /* 0x0A0 */ u8 unk_A0[0x50];
    /* 0x0F0 */ u8 unk_F0[0x8C];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
} Obj_0017D0A0;

typedef struct Obj_0017D5C0 {
    /* 0x000 */ u8 pad_0[0x10];
    /* 0x010 */ Vec unk_10;
    /* 0x020 */ Vec unk_20;
    /* 0x030 */ u8 pad_30[0x20];
    /* 0x050 */ u8 unk_50[0x50];
    /* 0x0A0 */ u8 unk_A0[0x50];
    /* 0x0F0 */ u8 unk_F0[0x8C];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
} Obj_0017D5C0;

f32 func_0012E920(Vec *arg0);

void func_0017C510(Obj2F8 *arg0)
{
    switch (func_0016FA80(3)) {
    case 0:
        func_0017A5B0(arg0);
        break;
    case 1:
        func_0017A640(arg0);
        break;
    case 2:
        func_0017A950(arg0);
        break;
    case 3:
        func_0017A640(arg0);
        break;
    }
    arg0->unk_4E9 = 1;
}

/* the cross product of +0x250 and +0x260 scales into +0x280; their dot product,
   held between 0.5 and 1.0 by the EE's min.s/max.s, scales +0x250 into +0x270 */
void func_0017C5C0(Obj2F8 *arg0)
{
    Vec cross;
    register f32 d;
    register f32 half;
    register f32 one;
    register Vec *out;
    register Vec *b;
    register Vec *a;

    a = &arg0->unk_250;
    b = &arg0->unk_260;
    out = &cross;
    asm {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf3, vf2, vf1
        sqc2 vf3, 0(out)
    }
    func_0012E9A0(&arg0->unk_280, &cross, &arg0->unk_280, arg0->unk_4FC * func_0012E920(&cross));
    d = func_0012E950(&arg0->unk_250, &arg0->unk_260);
    one = 1.0f;
    half = 0.5f;
    asm {
        min.s d, one, d
        max.s d, half, d
    }
    func_0012E9A0(&arg0->unk_270, &arg0->unk_250, &arg0->unk_270, arg0->unk_500 * d);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017C510", func_0017C660);

Obj_0017C7A0 *func_0017C7A0(Obj_0017C7A0 *arg0)
{
    func_0017B170(arg0);
    arg0->unk_0 = &D_0069D320;
    arg0->unk_16C = 61.0f;
    return arg0;
}

s32 **func_0017C7E0(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069D320;
        func_0017B7A0(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017C510", func_0017C840);

s32 **func_0017CA50(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069D390;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* steps the first unk_50 elements: unk_10 through func_0012E9A0 with the scratchpad block at 0x70000BB0,
   scaled by the word at 0x3064 and added into unk_0; then unk_3068 decays by 0.96, and the result is 0
   once unk_306C, grown by unk_3070, no longer exceeds unk_3070 */
s32 func_0017CAB0(Obj_0017CAB0 *arg0) {
    s32 n;
    register Elem_0017CAB0 *e;
    Obj_0017CAB0 *p;
    register s32 k;
    register Vec *v;

    p = arg0;
    n = p->unk_50;
    e = p->unk_60;
    while (n--) {
        func_0012E9A0(&e->unk_10, (Vec *)0x70000BB0, &e->unk_10, p->unk_3060);
        v = &e->unk_10;
        k = p->unk_3064;
        asm {
            nop
            lqc2      vf1, 0(v)
            qmtc2.ni  k, vf2
            vmulx.xyz vf1, vf1, vf2x
            sqc2      vf1, 0(v)
            lqc2      vf1, 0(e)
            lqc2      vf2, 0(v)
            vadd.xyz  vf1, vf1, vf2
            sqc2      vf1, 0(e)
        }
        e->unk_2C += p->unk_3070;
        e++;
    }
    func_0012D5E0(&p->unk_3090, p->unk_3068, p->unk_3080, p->unk_3084, p->unk_3088);
    p->unk_3068 *= 0.96f;
    p->unk_306C += p->unk_3070;
    if (p->unk_306C <= p->unk_3070)
        return 0;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017C510", func_0017CBC0);

/* two passes through func_00125350: the point arg1 + (arg2 + arg3) with the pair at +0x16B0 set (0, 1),
   then arg1 - (arg2 + arg3) with the pair set (1, 0) */
void func_0017CCE0(void *arg0, Vec *arg1, Vec *arg2, Vec *arg3)
{
    inline_00156B40(D_006A6730, 0.0f, 1.0f);
    inline_00156B40_2(D_006A6730, arg1->x + (arg2->x + arg3->x), arg1->y + (arg2->y + arg3->y),
                      arg1->z + (arg2->z + arg3->z));

    inline_00156B40(D_006A6730, 1.0f, 0.0f);
    inline_00156B40_2(D_006A6730, arg1->x + (-arg2->x - arg3->x), arg1->y + (-arg2->y - arg3->y),
                      arg1->z + (-arg2->z - arg3->z));
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017C510", func_0017CE00);

s32 **func_0017D040(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069D3C0;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

extern "C" {
void func_0012C8F0(void *arg0, void *arg1);
void func_0012D430(void *arg0);
void func_0012D450(void *arg0, f32 arg1, f32 arg2, f32 arg3);
s32 func_0017D0A0(Obj_0017D0A0 *arg0);
}

/* the vector at +0x10 advanced by the one at +0x20, which then decays by 0.98;
   the blocks at +0x50/+0xA0/+0xF0 rebuilt around it; returns 0 once +0x17C,
   stepped by +0x180, is no longer positive */
s32 func_0017D0A0(Obj_0017D0A0 *arg0) {
    s32 r;

    func_0012E9A0(&arg0->unk_20, &D_006A6B80->m11(&arg0->unk_10)->vec0, &arg0->unk_20, 0.25f);

    inline_0015A4A0(&arg0->unk_10, &arg0->unk_20);
    inline_00156B40_4(&arg0->unk_20, &arg0->unk_20, 0.98f);

    func_0012C8F0(arg0->unk_A0, arg0->unk_F0);
    func_0012D430(arg0->unk_50);
    func_0012D450(arg0->unk_50, arg0->unk_10.x, arg0->unk_10.y, arg0->unk_10.z);
    func_0012C8F0(arg0->unk_50, arg0->unk_A0);

    r = 1;
    arg0->unk_17C += arg0->unk_180;
    if (arg0->unk_17C <= 0.0f) {
        r = 0;
    }
    return r;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017C510", func_0017D190);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017C510", func_0017D320);

s32 **func_0017D560(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069D3F0;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

extern "C" {
void func_0012C8F0(void *arg0, void *arg1);
void func_0012D430(void *arg0);
void func_0012D450(void *arg0, f32 arg1, f32 arg2, f32 arg3);

s32 func_0017D5C0(Obj_0017D5C0 *arg0);
}

/* Probably one step of a moving object: the vector at +0x20 is added into the one at +0x10
   and scaled by 0.98, the blocks at +0x50 and +0xA0 are rebuilt from the vector at +0x10;
   returns 0 once the value at +0x17C, stepped by +0x180, falls to zero or below. */
s32 func_0017D5C0(Obj_0017D5C0 *arg0) {
    s32 result;

    func_0012E9A0(&arg0->unk_20, &D_006A6B80->m11(&arg0->unk_10)->vec0, &arg0->unk_20, 0.25f);

    inline_0015A4A0(&arg0->unk_10, &arg0->unk_20);
    inline_00156B40_4(&arg0->unk_20, &arg0->unk_20, 0.98f);

    func_0012C8F0(arg0->unk_A0, arg0->unk_F0);
    func_0012D430(arg0->unk_50);
    func_0012D450(arg0->unk_50, arg0->unk_10.x, arg0->unk_10.y, arg0->unk_10.z);
    func_0012C8F0(arg0->unk_50, arg0->unk_A0);

    result = 1;
    arg0->unk_17C += arg0->unk_180;
    if (arg0->unk_17C <= 0.0f) {
        result = 0;
    }
    return result;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017C510", func_0017D6B0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0017C510", func_0017D950);

s32 **func_0017DB90(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069D420;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

}
