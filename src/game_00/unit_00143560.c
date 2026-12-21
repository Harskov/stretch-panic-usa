#include "common.h"
#include "obj_006A6730.h"

extern s32 D_0069C840;

void func_00172E80();

void __dl__FPv(void *);

extern s32 D_0069C810;

extern s32 D_0069C7E0;

typedef struct Obj_00144430 {
    u8 pad_0[0x50];
    /* 0x50 */ Vec unk_50;
    /* 0x60 */ Vec unk_60;
    u8 pad_70[0x4];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    u8 pad_80[0x4];
    /* 0x84 */ s32 unk_84;
} Obj_00144430;

void func_0012E9A0(Vec *, Vec *, Vec *, f32);

extern s32 D_0020F900;

extern s32 D_0062FDC0;

extern s32 D_005CC590;

typedef struct Obj_00144080 {
    u8 pad_0[0x50];
    /* 0x50 */ Elem_006A6730 unk_50;
    /* 0xA0 */ f32 unk_A0;
    u8 pad_A4[0x8];
    /* 0xAC */ f32 unk_AC;
    /* 0xB0 */ f32 unk_B0;
    u8 pad_B4[0x4];
    /* 0xB8 */ s32 unk_B8;
} Obj_00144080;

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00143560", func_00143560);

s32 **func_001436A0(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069C840;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00143560", func_00143700);

/* Replaces the low fourteen flag bits with 0x1E00 before selecting the data block. */
void func_00143770(void) {
    func_00127930(D_006A6730, 0);
    func_00127930(D_006A6730, 8);
    func_00127930(D_006A6730, 5);
    inline_00178990(D_006A6730, D_006A6730->flags_360 & ~0x3FFF);
    inline_00178990(D_006A6730, D_006A6730->flags_360 | 0x1E00);
    func_001277C0(D_006A6730, 1);
    func_00127840(D_006A6730, 0, 2, 0, 1, 0.0f);
    func_00125D20(D_006A6730, 0, &D_0020F900);
}

void func_00143900(void) {
    func_00127BA0(D_006A6730);
    func_00127BA0(D_006A6730);
    func_00127BA0(D_006A6730);
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00143560", func_00143940);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00143560", func_00143C80);

s32 **func_00143DF0(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069C810;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00143560", func_00143E50);

/* Replaces the low fourteen flag bits with 0x1E00 before selecting the data block. */
void func_00143EB0(void) {
    func_00127930(D_006A6730, 0);
    func_00127930(D_006A6730, 8);
    func_00127930(D_006A6730, 5);
    inline_00178990(D_006A6730, D_006A6730->flags_360 & ~0x3FFF);
    inline_00178990(D_006A6730, D_006A6730->flags_360 | 0x1E00);
    func_001277C0(D_006A6730, 1);
    func_00127840(D_006A6730, 0, 2, 0, 1, 0.0f);
    func_00125D20(D_006A6730, 0, &D_0062FDC0);
}

void func_00144040(void) {
    func_00127BA0(D_006A6730);
    func_00127BA0(D_006A6730);
    func_00127BA0(D_006A6730);
}

/* pushes the object's matrix onto the selected stack, sends a square of four vertices at
   (+-half, 0, +-half) with the colour 128/255 and the alpha at +0xB0, then pops the stack */
void func_00144080(Obj_00144080 *arg0) {
    f32 half;

    func_00127810(D_006A6730, arg0->unk_B8);
    half = arg0->unk_AC * arg0->unk_A0;
    inline_0013E530(D_006A6730, &arg0->unk_50);
    func_001250F0(D_006A6730, 4);
    inline_00156B40_3(D_006A6730, 0.50196081f, 0.50196081f, 0.50196081f, arg0->unk_B0);
    inline_00156B40(D_006A6730, 0.0f, 0.0f);
    inline_00156B40_2(D_006A6730, -half, 0.0f, -half);
    inline_00156B40(D_006A6730, 0.0f, 1.0f);
    inline_00156B40_2(D_006A6730, -half, 0.0f, half);
    inline_00156B40(D_006A6730, 1.0f, 0.0f);
    inline_00156B40_2(D_006A6730, half, 0.0f, -half);
    inline_00156B40(D_006A6730, 1.0f, 1.0f);
    inline_00156B40_2(D_006A6730, half, 0.0f, half);
    func_00125260(D_006A6730);
    inline_0013E530_2(D_006A6730);
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00143560", func_00144280);

s32 **func_001443D0(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069C7E0;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* Advances the blend until the counter exceeds the limit at +0x74. */
s32 func_00144430(Obj_00144430 *arg0) {
    f32 t;

    register s32 n = arg0->unk_84;
    register f32 bits;
    register f32 value;
    asm volatile {
        mtc1 n, bits
        cvt.s.w value, bits
    }
    t = arg0->unk_78 * value;
    arg0->unk_7C = t;
    func_0012E9A0(&arg0->unk_50, &arg0->unk_60, &arg0->unk_50, 1.0f - t);
    arg0->unk_84 = arg0->unk_84 + 1;
    return arg0->unk_84 <= arg0->unk_74;
}

/* Replaces the low fourteen flag bits with 0x1E00 before selecting the data block. */
void func_001444A0(void) {
    func_00127930(D_006A6730, 0);
    func_00127930(D_006A6730, 8);
    func_00127930(D_006A6730, 5);
    inline_00178990(D_006A6730, D_006A6730->flags_360 & ~0x3FFF);
    inline_00178990(D_006A6730, D_006A6730->flags_360 | 0x1E00);
    func_001277C0(D_006A6730, 1);
    func_00127840(D_006A6730, 0, 2, 0, 1, 0.0f);
    func_00125D20(D_006A6730, 0, &D_005CC590);
}

void func_00144630(void) {
    func_00127BA0(D_006A6730);
    func_00127BA0(D_006A6730);
    func_00127BA0(D_006A6730);
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00143560", func_00144670);
