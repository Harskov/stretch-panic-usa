#include "common.h"
#include "game_00/unit_0012C810.h"

#include "game_00/unit_0012DF10.h"

typedef struct Obj_0016B1D0 {
    u8 unk_0[0x40];
    Vec unk_40;
    u8 pad_50[0x100];
    Vec unk_150;
    u8 pad_160[0x10];
    Vec unk_170;
} Obj_0016B1D0;

typedef struct Obj_0016B170 {
    u8 unk_0[0x1A8];
    f32 unk_1A8;
    f32 unk_1AC;
} Obj_0016B170;

extern f32 sinf(f32);

typedef struct Obj_0016A550 {
    u8 pad_0[0x20];
    /* 0x020 */ Vec unk_20;
    u8 pad_30[0x10];
    /* 0x040 */ Vec unk_40;
    u8 pad_50[0x50];
    /* 0x0A0 */ Elem_006A6730 unk_A0;
    u8 pad_F0[0x90];
    /* 0x180 */ s32 unk_180;
    u8 pad_184[4];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u32 counter;
    u8 pad_190[4];
    /* 0x194 */ f32 unk_194;
} Obj_0016A550;

int rand(void);

/* Converts an integer to a float; the block keeps the constants that follow it from moving
   ahead of the conversion. */
static inline f32 inline_0016B6B0(register s32 n)
{
    register f32 value;
    register f32 bits;

    asm volatile {
        mtc1 n, bits
        cvt.s.w value, bits
    }
    return value;
}

/* Runs the stage that unk_188 selects and counts its calls in counter: unk_194 moves a quarter
   of the way to 1.5, then to 1.0, while unk_40 is added to unk_20. After 16 calls the second
   stage sets unk_180 and writes the block at +0xA0 instead. */
void func_0016A550(Obj_0016A550 *arg0) {
    switch (arg0->unk_188) {
    case 0:
        /* pi / 2 */
        arg0->unk_40.z = 1.5707964f;
        arg0->counter = 0;
        arg0->unk_188++;
        /* fallthrough */
    case 1:
        if (arg0->counter >= 8) {
            arg0->counter = 0;
            arg0->unk_188++;
        } else {
            arg0->unk_194 += 0.25f * (1.5f - arg0->unk_194);
            arg0->counter++;
        }
        break;
    case 2:
        if (arg0->counter >= 16) {
            arg0->unk_180 = 1;
            func_0012D430(&arg0->unk_A0);
            func_0012DBA0(&arg0->unk_A0, arg0->unk_20.x, arg0->unk_20.y, arg0->unk_20.z);
            return;
        }
        arg0->unk_194 += 0.25f * (1.0f - arg0->unk_194);
        arg0->counter++;
        break;
    }

    /* t = 1/6 */
    func_0012E9E0(&arg0->unk_40, &arg0->unk_40, &arg0->unk_40, 0.16666667f);
    {
        register Vec *src;
        register Vec *dst;
        dst = &arg0->unk_20;
        src = &arg0->unk_40;
        asm {
            lqc2 vf1, 0(dst)
            lqc2 vf2, 0(src)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016A550", func_0016A6C0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016A550", func_0016A970);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016A550", func_0016ACC0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016A550", func_0016B000);

/* the angle at +0x1A8 advances by pi/48 (0.06544985) a call; +0x1AC takes half its sine */
void func_0016B170(Obj_0016B170 *arg0) {
    f32 d = 0.06544985f;
    arg0->unk_1AC = 0.5f * sinf(arg0->unk_1A8);
    arg0->unk_1A8 = arg0->unk_1A8 + d;
}

void func_0016B1D0(Obj_0016B1D0 *arg0) {
    Vec v;
    register Vec *pv;
    register Vec *pa;

    v.x = -arg0->unk_170.x;
    v.y = -arg0->unk_170.y;
    v.z = -arg0->unk_170.z;
    pv = &v;
    pa = &arg0->unk_150;
    asm {
        lqc2 vf1, 0(pv)
        lqc2 vf2, 0(pa)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(pv)
        lqc2 vf1, 0(pa)
        lqc2 vf2, 0(pv)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf3, vf2, vf1
        sqc2 vf3, 0(pv)
    }
    func_0012E9A0(&arg0->unk_40, &v, &arg0->unk_40, 0.049087387f);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016A550", func_0016B250);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016A550", func_0016B480);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016A550", func_0016B5F0);

void func_0016B680(void) {
}

int func_0016B690(void) {
    return 0;
}

void func_0016B6A0(void) {
}

/* Returns a random value between min and max: rand() scaled by 2^-30 gives a number from
   -1 to 1, which is moved to the range 0 to 1 and then to the range asked for. */
f32 func_0016B6B0(f32 min, f32 max)
{
    f32 t = (1.0f + (1.0f - 9.313226e-10f * inline_0016B6B0(rand()))) / 2.0f;

    t = min + t * (max - min);
    return t;
}

void func_0016B730(Vec *arg0, Vec *arg1, Vec *arg2) {
    Vec v;

    func_0012E8E0(arg0, &v);
    func_0012E9E0(arg1, &v, arg2, func_0012E950(&v, arg1));
    func_0012E8A0(arg2);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016A550", func_0016B790);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016A550", func_0016B960);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016A550", func_0016BC10);
