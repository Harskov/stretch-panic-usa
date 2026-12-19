#include "common.h"
#include "obj_006A6730.h"

extern "C" {

/* A different object from Obj50: its vector pair sits at +0x10/+0x20, not +0x50/+0x60,
   and its counter at +0x54. Only the Vec type is shared. */
typedef struct Obj10 {
    unsigned char unk_00[0x10];
    /* 0x10 */ Vec unk_10;
    /* 0x20 */ Vec unk_20;
    unsigned char unk_30[0x20];
    /* 0x50 */ f32 unk_50;
    f32 unk_54;
    f32 unk_58;
    unsigned char unk_5C[0xC];
    /* 0x68 */ f32 unk_68;
} Obj10;

extern s32 D_0069CAF0;

void func_00172E80(...);

void __dl__FPv(void *);

extern s32 D_0069CB20;

class Sub_00162D20 {
public:
    virtual ~Sub_00162D20();
};

struct Obj_00162D20 {
    unsigned char unk_0[0x618];
    Sub_00162D20 *unk_618[16];
};

extern "C" void func_00162D20(Obj_00162D20 *arg0);

extern Vec D_006B3890;

extern Vec D_006B38A0;

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00162930", func_00162930);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00162930", func_00162AF0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00162930", func_00162B90);

void func_00162D20(Obj_00162D20 *arg0)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (arg0->unk_618[i] != 0) {
            delete arg0->unk_618[i];
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00162930", func_00162D90);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00162930", func_00163150);

void func_00163470(void) {
}

int func_00163480(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00162930", func_00163490);

s32 func_001636C0(Obj10 *o) {
    register Vec *v;
    register Vec *p;
    f32 a;
    f32 b;

    p = &o->unk_10;
    v = &o->unk_20;
    asm {
        lqc2 vf1, 0(p)
        lqc2 vf2, 0(v)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(p)
    }
    b = o->unk_58;
    a = o->unk_54;
    a = a - b;
    o->unk_54 = a;
    if (a <= 0.0f) {
        return 0;
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00162930", func_00163710);

s32 **func_00163A30(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069CAF0;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00162930", func_00163A90);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00162930", func_00163B60);

/* Sends four points around unk_10: each adds or subtracts D_006B3890 and D_006B38A0, both scaled
   by unk_50 * unk_68. The pair sent with a point steps by a quarter, chosen by unk_58 and unk_54:
   probably one cell of a texture four cells wide and high. */
void func_00163CC0(Obj10 *o)
{
    register Vec *dst;
    register Vec *src;
    register Vec *dst2;
    register Vec *src2;
    register f32 scale;
    Vec a;
    Vec b;

    scale = o->unk_50 * o->unk_68;
    src = &D_006B3890;
    dst = &a;
    asm {
        mfc1 v0, scale
        lqc2 vf1, 0(src)
        qmtc2.ni v0, vf2
        vmulx.xyz vf1, vf1, vf2x
        sqc2 vf1, 0(dst)
    }
    scale = o->unk_50 * o->unk_68;
    dst2 = &b;
    src2 = &D_006B38A0;
    asm {
        mfc1 v0, scale
        lqc2 vf1, 0(src2)
        qmtc2.ni v0, vf2
        vmulx.xyz vf1, vf1, vf2x
        sqc2 vf1, 0(dst2)
    }

    func_001250F0(D_006A6730, 4);
    inline_00156B40_3(D_006A6730, 0.5f, 0.5f, 0.5f, 1.0f);

    inline_00156B40(D_006A6730, 0.25f * o->unk_58, 1.0f - 0.25f * o->unk_54 - 0.25f);
    inline_00156B40_2(D_006A6730, o->unk_10.x + (a.x + b.x), o->unk_10.y + (a.y + b.y), o->unk_10.z + (a.z + b.z));

    inline_00156B40(D_006A6730, 0.25f * o->unk_58, 1.0f - 0.25f * o->unk_54);
    inline_00156B40_2(D_006A6730, o->unk_10.x + (a.x - b.x), o->unk_10.y + (a.y - b.y), o->unk_10.z + (a.z - b.z));

    inline_00156B40(D_006A6730, 0.25f + 0.25f * o->unk_58, 1.0f - 0.25f * o->unk_54 - 0.25f);
    inline_00156B40_2(D_006A6730, o->unk_10.x + (-a.x + b.x), o->unk_10.y + (-a.y + b.y), o->unk_10.z + (-a.z + b.z));

    inline_00156B40(D_006A6730, 0.25f + 0.25f * o->unk_58, 1.0f - 0.25f * o->unk_54);
    inline_00156B40_2(D_006A6730, o->unk_10.x + (-a.x - b.x), o->unk_10.y + (-a.y - b.y), o->unk_10.z + (-a.z - b.z));

    func_00125260(D_006A6730);
}

s32 **func_00163FE0(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069CB20;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

}
