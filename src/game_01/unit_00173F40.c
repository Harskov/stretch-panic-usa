#include "common.h"
#include "obj_006A6730.h"
#include "game_01/obj50.h"
#include "vec.h"

extern s32 D_0069CF90;

void func_00172DA0();

typedef struct Obj_001753F0 {
    void *unk_0;
    u8 unk_4[0xC];
    u128 unk_10;
    u8 unk_20[0x30];
    /* 0x50 */ s32 counter_50;
    f32 unk_54;
    f32 unk_58;
    /* 0x5C */ s32 counter_5C;
    Quad unk_60;
    Quad unk_70;
} Obj_001753F0;

extern s32 D_0069CF60;

typedef struct Obj_00174EF0 {
    void *unk_0;
    u8 unk_4[0xC];
    u128 unk_10;
    u8 unk_20[0x30];
    s32 unk_50;
    f32 unk_54;
    f32 unk_58;
    s32 unk_5C;
    f32 unk_60;
    s32 unk_64;
    f32 unk_68;
    u8 pad_6C[4];
    u128 unk_70;
    u128 unk_80;
} Obj_00174EF0;

extern s32 D_0069CF00;

void func_00172E80();

void __dl__FPv(void *);

typedef struct Obj_00174860 {
    /* 0x00 */ s32 *unk_0;
    unsigned char unk_04[0x74];
    /* 0x78 */ void *unk_78;
} Obj_00174860;

extern s32 D_0069CF30;

void __dla__FPv(void *);

typedef struct Elem_00174A40 {
    /* 0x00 */ Vec unk_0;
    /* 0x10 */ Vec unk_10;
} Elem_00174A40;

typedef struct Obj_00174A40 {
    u8 unk_0[0x60];
    /* 0x60 */ Vec unk_60;
    /* 0x70 */ s32 unk_70;
    u8 pad_74[4];
    /* 0x78 */ Elem_00174A40 *unk_78;
} Obj_00174A40;

extern Vec D_006B3890;

extern Vec D_006B38A0;

void func_00123F50(Vec *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);

void func_00174DD0(void *arg0, Vec *arg1, Vec *arg2, Vec *arg3);

extern Quad D_001A0A20;

s32 rand();

void func_0012EE10();

f32 func_00141B10(s32);

typedef struct Elem_001748D0 {
    /* 0x00 */ Vec unk_0;
    /* 0x10 */ Vec unk_10;
} Elem_001748D0;

typedef struct Obj_001748D0 {
    u8 pad_0[0x10];
    /* 0x10 */ Vec unk_10;
    u8 pad_20[0x4C];
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ u8 unk_74;
    u8 pad_75[3];
    /* 0x78 */ Elem_001748D0 *unk_78;
} Obj_001748D0;

void func_00174B30(Obj_001748D0 *arg0, Elem_001748D0 *arg1);

f32 func_0012E920(Vec *arg0);

f32 func_0012E820(Vec *arg0);

void func_0012E9A0(Vec *arg0, Vec *arg1, Vec *arg2, f32 arg3);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00173F40", func_00173F40);

s32 **func_00174150(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069CF00;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

s32 func_001741B0(Obj50 *arg0) {
    register Vec *v;
    register Vec *p;
    f32 t;
    s32 r;

    arg0->unk_70 = arg0->unk_70 * arg0->unk_74;
    arg0->unk_74 = arg0->unk_74 * arg0->unk_78;

    p = &arg0->unk_50;
    v = &arg0->unk_60;
    asm {
        lqc2 vf1, 0(p)
        lqc2 vf2, 0(v)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(p)
    }

    t = arg0->unk_A0;
    arg0->unk_9C = arg0->unk_9C + t;

    if (!(arg0->unk_A0 <= 0.0f) && !(arg0->unk_9C <= 1.0f)) {
        arg0->unk_9C = 1.0f;
        arg0->unk_A0 = 0.0f;
    }

    r = 1;
    if (arg0->unk_9C <= 0.0f) {
        r = 0;
    }
    return r;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00173F40", func_00174270);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00173F40", func_00174620);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00173F40", func_00174730);

Obj_00174860 *func_00174860(Obj_00174860 *self, s16 flags) {
    if (self != 0) {
        self->unk_0 = &D_0069CF30;
        __dla__FPv(self->unk_78);
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* Updates each element using the horizontal distance after testing its height.
   With unk_74 set to 1, the countdown takes 128 calls per unit. */
s32 func_001748D0(Obj_001748D0 *arg0)
{
    Vec diff;
    Elem_001748D0 *e;
    s32 i;

    e = arg0->unk_78;
    for (i = 0; i != arg0->unk_70; i++) {
        {
            register Vec *to = &diff;
            register Vec *lhs = &arg0->unk_10;
            register Vec *rhs = &e->unk_0;
            asm {
                lqc2      vf1, 0(lhs)
                lqc2      vf2, 0(rhs)
                vsub.xyz  vf1, vf1, vf2
                sqc2      vf1, 0(to)
            }
        }
        if (diff.y < -15.0f) {
            func_00174B30(arg0, e);
        }
        diff.y = 0.0f;
        func_0012E9A0(&e->unk_10, &diff, &e->unk_10, 0.015f * func_0012E920(&diff));
        e->unk_10.y += 0.005f / (0.0025f + func_0012E820(&diff));
        inline_0015A4A0(&e->unk_0, &e->unk_10);
        inline_00156B40_4(&e->unk_10, &e->unk_10, 0.985f);
        e++;
    }
    if (arg0->unk_74 == 1) {
        arg0->unk_6C -= 0.0078125f;
        if (arg0->unk_6C <= 0.0f) {
            return 0;
        }
    }
    return 1;
}

/* Scales the two global vectors by 0.15 and calls func_00174DD0 with them for each of the
   unk_70 elements at unk_78. */
void func_00174A40(Obj_00174A40 *arg0)
{
    Vec scaled0;
    Vec scaled1;
    f32 scale = 0.15f;
    f32 w;
    f32 z;
    f32 y;
    f32 x;
    s32 i;
    Elem_00174A40 *e;

    inline_00156B40_4(&scaled0, &D_006B3890, scale);
    inline_00156B40_4(&scaled1, &D_006B38A0, scale);

    func_001250F0(D_006A6730, 6);
    w = arg0->unk_60.w;
    z = arg0->unk_60.z;
    y = arg0->unk_60.y;
    x = arg0->unk_60.x;
    func_00123F50(&D_006A6730->unk_1690.vec0, x, y, z, w);
    e = arg0->unk_78;
    for (i = 0; i != arg0->unk_70; i++) {
        func_00174DD0(arg0, &e->unk_0, &scaled0, &scaled1);
        e++;
    }
    func_00125260(D_006A6730);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00173F40", func_00174B30);

/* two passes through func_00125350: the point arg1 + (arg2 + arg3) with the pair at +0x16B0 set (0, 1),
   then arg1 - (arg2 + arg3) with the pair set (1, 0) */
void func_00174DD0(void *arg0, Vec *arg1, Vec *arg2, Vec *arg3)
{
    inline_00156B40(D_006A6730, 0.0f, 1.0f);
    inline_00156B40_2(D_006A6730, arg1->x + (arg2->x + arg3->x), arg1->y + (arg2->y + arg3->y),
                      arg1->z + (arg2->z + arg3->z));

    inline_00156B40(D_006A6730, 1.0f, 0.0f);
    inline_00156B40_2(D_006A6730, arg1->x + (-arg2->x - arg3->x), arg1->y + (-arg2->y - arg3->y),
                      arg1->z + (-arg2->z - arg3->z));
}

Obj_00174EF0 *func_00174EF0(Obj_00174EF0 *arg0, void *arg1, u128 *arg2, f32 arg6, u128 *arg3, u128 *arg4, f32 arg7, s32 arg5) {
    func_00172DA0(arg0, arg1, 0);
    arg0->unk_0 = &D_0069CF60;
    arg0->unk_10 = *arg2;
    arg0->unk_50 = 0;
    arg0->unk_54 = arg7;
    arg0->unk_58 = arg7;
    arg0->unk_5C = 0;
    arg0->unk_60 = arg6;
    arg0->unk_64 = arg5;
    arg0->unk_68 = 0.25f;
    arg0->unk_70 = *arg3;
    arg0->unk_80 = *arg4;
    return arg0;
}

s32 **func_00174FB0(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069CF60;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00173F40", func_00175010);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00173F40", func_001750C0);

Obj_001753F0 *func_001753F0(Obj_001753F0 *arg0, void *arg1, u128 *arg2, Quad *arg3, Quad *arg4, f32 arg5, s32 arg6) {
    func_00172DA0(arg0, arg1, 0);
    arg0->unk_0 = &D_0069CF90;
    arg0->unk_10 = *arg2;
    arg0->counter_50 = 0;
    arg0->unk_54 = arg5;
    arg0->unk_58 = arg5;
    arg0->counter_5C = arg6;
    arg0->unk_60 = *arg3;
    arg0->unk_70 = *arg4;
    return arg0;
}

s32 **func_00175490(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069CF90;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* steps the object: a randomised value from +0x54 into +0x58 (the bias halves on odd
   pairs of frames), +0x70 added into +0x60, reset once its w reaches 1; returns 0 when
   w has gone negative or the counter at +0x5C runs out */
s32 func_001754F0(Obj_001753F0 *o)
{
    f32 scaled;

    o->counter_50++;
    if (o->counter_50 & 2) {
        scaled = 0.125f * o->unk_54;
        o->unk_58 = scaled - 9.313225746154785e-10f * scaled * func_00141B10(rand()) + 0.5f * o->unk_54;
    } else {
        scaled = 0.125f * o->unk_54;
        o->unk_58 = scaled - 9.313225746154785e-10f * scaled * func_00141B10(rand()) + 0.25f * o->unk_54;
    }
    func_0012EE10(&o->unk_60, &o->unk_70, &o->unk_60);
    if (o->unk_60.vec0.w >= 1.0f) {
        o->unk_60.vec0.w = 1.0f;
        o->unk_70 = D_001A0A20;
    }
    if (o->unk_60.vec0.w < 0.0f)
        return 0;
    o->counter_5C--;
    return o->counter_5C != 0;
}
