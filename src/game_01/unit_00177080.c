#include "common.h"
#include "game_00/unit_0012DF10.h"
#include "vec.h"

typedef struct Obj_00177FF0 {
    u8 pad_0[0x4E9];
    u8 unk_4E9;
} Obj_00177FF0;

void func_0017A5B0();

typedef struct Sub_00177080 {
    u8 pad_0[0x30];
    /* 0x30 */ Quad unk_30;
} Sub_00177080;

typedef struct Obj_00177170 {
    u8 pad_0[0x50];
    /* 0x50 */ Sub_00177080 *unk_50;
    u8 pad_54[0xC];
    /* 0x60 */ Vec unk_60;
    /* 0x70 */ Quad unk_70;
    /* 0x80 */ Vec unk_80;
    /* 0x90 */ Vec unk_90;
    /* 0xA0 */ Vec unk_A0;
    /* 0xB0 */ Quad unk_B0;
    /* 0xC0 */ f32 unk_C0;
    /* 0xC4 */ f32 unk_C4;
} Obj_00177170;

extern Quad D_00677D60;

void func_0016FDE0(s32 a0, s32 a1, s32 a2, Quad *a3, Quad *t0, Quad *t1, f32 f12, f32 f13);

extern s32 D_0069D0E0;

void func_0017B7A0();

void __dl__FPv(void *);

extern s32 D_0069D150;

void func_00172E80();

typedef struct Obj_00178380 {
    u8 pad_0[0x10];
    Vec unk_10;
    Vec unk_20;
    u8 pad_30[0x2C];
    f32 unk_5C;
    u8 pad_60[0x10];
    f32 unk_70;
    u8 pad_74[0x1C];
    Vec unk_90;
    Vec unk_A0;
    f32 unk_B0;
    f32 unk_B4;
    f32 unk_B8;
    f32 unk_BC;
    f32 unk_C0;
    f32 unk_C4;
    f32 unk_C8;
    f32 unk_CC;
} Obj_00178380;

int rand(void);

void func_0012CA60(Sub_00177080 *, Vec *, Vec *);

/* converts n to a float with the FPU's own instruction */
static inline f32 inline_00177080(register s32 n)
{
    register f32 bits;
    register f32 value;

    asm volatile {
        mtc1    n, bits
        cvt.s.w value, bits
    }
    return value;
}

/* returns a random number between plus and minus half of range; rand() is below 2^31 */
static inline f32 inline_00177080_2(f32 range)
{
    f32 r = inline_00177080(rand());

    return range * 0.5f - range / 2147483648.0f * r;
}

/* Copies the quad at +0x30 of the object at unk_50 to unk_70. Multiplies unk_60 by the matrix of the
   same object, scales the result by a random factor between 0.65 and 1.35, and writes to unk_80,
   unk_90 and unk_A0 the points 0.3, 0.7 and 1.0 of the way along it from unk_70. */
s32 func_00177080(Obj_00177170 *arg0)
{
    Vec step;

    arg0->unk_70 = arg0->unk_50->unk_30;
    func_0012CA60(arg0->unk_50, &arg0->unk_60, &step);
    inline_00156B40_4(&step, &step, 1.0f + inline_00177080_2(0.7f));
    func_0012E9A0(&arg0->unk_70.vec0, &step, &arg0->unk_80, 0.3f);
    func_0012E9A0(&arg0->unk_70.vec0, &step, &arg0->unk_90, 0.7f);
    func_0012E9A0(&arg0->unk_70.vec0, &step, &arg0->unk_A0, 1.0f);
    return 1;
}

void func_00177170(Obj_00177170 *arg0)
{
    Quad local;

    local = D_00677D60;
    func_0016FDE0(4, 4, 0, &arg0->unk_70, &arg0->unk_B0, &local, arg0->unk_C0, arg0->unk_C4);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00177080", func_001771C0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00177080", func_001774A0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00177080", func_00177540);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00177080", func_00177A30);

void func_00177CF0(void)
{
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00177080", func_00177D00);

s32 **func_00177F90(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069D0E0;
        func_0017B7A0(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

void func_00177FF0(Obj_00177FF0 *arg0)
{
    func_0017A5B0(arg0);
    arg0->unk_4E9 = 0;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00177080", func_00178020);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00177080", func_001780C0);

s32 **func_00178320(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069D150;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

s32 func_00178380(Obj_00178380 *arg0)
{
    func_0012E9A0(&arg0->unk_10, &arg0->unk_20, &arg0->unk_90, arg0->unk_B0);
    func_0012E9A0(&arg0->unk_10, &arg0->unk_20, &arg0->unk_A0, arg0->unk_BC);
    arg0->unk_B0 += arg0->unk_B4;
    arg0->unk_B4 += arg0->unk_B8;
    arg0->unk_BC += arg0->unk_C0;
    arg0->unk_C0 += arg0->unk_C4;
    arg0->unk_70 += arg0->unk_C8;
    arg0->unk_5C += arg0->unk_CC;
    if (arg0->unk_70 < 0.001f) {
        return 0;
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00177080", func_00178460);
