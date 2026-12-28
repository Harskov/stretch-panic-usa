#include "common.h"

extern void __dl__FPv(void *p);

#include "obj_006A6730.h"

typedef struct Elem_001A0850 {
    /* 0x00 */ u8 unk_0;
    /* 0x01 */ u8 unk_1;
    /* 0x02 */ u8 unk_2;
    /* 0x03 */ u8 unk_3;
} Elem_001A0850;

typedef struct Obj_001A0840 {
    /* 0x00 */ s32 unk_0;
    u8 pad_4[0xC];
    /* 0x10 */ Elem_001A0850 unk_10[12];
} Obj_001A0840;

extern Obj_001A0840 D_001A0840;

extern s32 D_0069F794;

extern s32 D_006A6980;

extern s32 D_006A6990;

extern s32 D_006A6998;

extern s32 D_006A69A0;

extern u8 D_006A69A8;

extern u8 D_006A69D0;

extern u8 D_006A69D8;

extern u8 D_006A69E0;

extern u8 D_006A69E8;

extern u8 D_006A69F0;

extern s32 D_006AF098;

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00127570", func_00127570);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00127570", func_00127650);

void func_001276F0(Obj_006A6730 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    arg0->unk_90 = 1;
    arg0->unk_60 = (u64)(u32)arg1
        | (u64)(u32)((arg1 + arg3 - 1) << 16)
        | ((u64)(u32)arg2 << 32)
        | ((u64)(u32)(arg2 + arg4 - 1) << 48);
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00127570", func_00127750);

void func_001277C0(Obj_006A6730 *arg0, s32 arg1)
{
    arg0->unk_90 = 1;
    arg0->unk_40 = (((u64)(u32)arg1 & 1) << 32) | (arg0->unk_40 & ~0x100000000ULL);
}

void func_00127810(Obj_006A6730 *arg0, s32 arg1)
{
    arg0->unk_90 = 1;
    arg0->unk_70 = (arg1 << 17) | (arg0->unk_70 & ~0x60000);
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00127570", func_00127840);

/* Replaces bits 1 to 13 of the 64-bit word at +0x70: arg1 from bit 1, arg3 scaled by 128
   from bit 4, arg2 from bit 12. Sets the byte at +0x90 as the functions beside it do. */
void func_001278A0(Obj_006A6730 *arg0, s32 arg1, s32 arg2, f32 arg3)
{
    register f32 scaled;
    register s32 fixed;
    u64 bits;

    scaled = arg3 * 128.0f;
    /* converts the scaled value to an integer in place */
    asm {
        .set noreorder
        cvt.w.s scaled, scaled
        mfc1 fixed, scaled
        .set reorder
    }
    arg0->unk_90 = 1;
    bits = (arg2 << 12) | ((arg1 << 1) | (fixed << 4));
    arg0->unk_70 = bits | (arg0->unk_70 & ~0x3FFE);
}

void func_00127900(Obj_006A6730 *arg0, s32 arg1)
{
    arg0->unk_90 = 1;
    arg0->unk_70 = (arg1 << 15) | (arg0->unk_70 & ~0x8000);
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00127570", func_00127930);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00127570", func_00127BA0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00127570", func_00127FD0);

/* Returns its argument; func_00127FD0 hands its address on as a callback
   beside func_00128B40. */
void *func_00128B30(void *p)
{
    return p;
}

void *func_00128B40(void *p, s16 flags)
{
    if (p != 0) {
        if (flags > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

void func_00128B90(void)
{
    D_001A0840.unk_0 = 0;
    D_006A69F0 = 0;
    D_006A69D0 = 0;
    D_006A69E8 = 0;
    D_006A69A0 = 0;
    D_006A6990 = 0x10;
    D_006A6998 = -0x11;
    D_006A69D8 = 1;
    D_006A69E0 = 1;
    D_006A69A8 = 1;
    D_006A6980 = D_0069F794;
}

void func_00128C00(void)
{
    s32 i;

    D_006A69F0 = 0;
    D_006AF098 = 0;
    for (i = 0; i < 12; i++) {
        D_001A0840.unk_10[i].unk_2 = 0;
        D_001A0840.unk_10[i].unk_3 = 0;
    }
}
