#include "common.h"

void func_00122C30(s32 arg0, s32 arg1);

typedef struct Obj_00125CF0 {
    u8 pad_0[0xF0];
    u64 unk_F0;
    u8 pad_F8[0x18];
    u8 unk_110;
} Obj_00125CF0;

typedef struct Obj_00126900 {
    u8 pad_0[0x350];
    u32 unk_350;
    u8 pad_354[0x156C];
    s32 unk_18C0[4];
    Quad unk_18D0[4];
    u128 unk_1910[4];
} Obj_00126900;

void *__nw__FUi(unsigned int size);

void func_00122AE0();

extern s64 D_001972C0[];

extern s32 D_001972D0;

void func_00125690(s32 arg0, s32 arg1)
{
    D_001972D0 = (s32)&D_001972C0[arg1];
}

void *func_001256B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    void *obj;

    if ((obj = __nw__FUi(0x20)) != 0) {
        func_00122AE0(obj, arg1, arg2, arg3, arg4);
    }
    return obj;
}

void func_00125730(s32 arg0, s32 arg1)
{
    func_00122C30(arg1, 1);
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00125690", func_00125740);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00125690", func_00125820);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00125690", func_00125B50);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00125690", func_00125C30);

/* Replaces bits 1 to 13 of the 64-bit word at +0xF0: arg1 from bit 1, arg3 scaled by 128
   from bit 4, arg2 from bit 12. Sets the byte at +0x110 as func_00125CF0 does. */
void func_00125C90(Obj_00125CF0 *arg0, s32 arg1, s32 arg2, f32 arg3)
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
    arg0->unk_110 = 1;
    bits = (arg2 << 12) | ((arg1 << 1) | (fixed << 4));
    arg0->unk_F0 = bits | (arg0->unk_F0 & ~0x3FFE);
}

void func_00125CF0(Obj_00125CF0 *arg0, s32 arg1)
{
    arg0->unk_110 = 1;
    arg0->unk_F0 = (arg1 << 15) | (arg0->unk_F0 & ~0x8000);
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00125690", func_00125D20);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00125690", func_00125EA0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00125690", func_00126140);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00125690", func_00126320);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00125690", func_001265C0);

void func_00126880(Obj_00126900 *arg0, s32 arg1, s32 arg2)
{
    arg0->unk_350 |= 0x2000;
    arg0->unk_18C0[arg1] = arg2;
    switch (arg2) {
    case 3:
        switch (arg1) {
        case 0:
            arg0->unk_18D0[0].vec0.x = 0.5f;
            arg0->unk_18D0[0].vec0.y = 0.0f;
            arg0->unk_18D0[0].vec0.z = 0.0f;
            arg0->unk_18D0[0].vec0.w = 0.5f;
            break;
        case 1:
            arg0->unk_18D0[1].vec0.x = 0.0f;
            arg0->unk_18D0[1].vec0.y = -0.5f;
            arg0->unk_18D0[1].vec0.z = 0.0f;
            arg0->unk_18D0[1].vec0.w = 0.5f;
            break;
        }
        break;
    }
}

void func_00126900(Obj_00126900 *arg0, s32 arg1, s32 arg2, u128 *arg3)
{
    arg0->unk_350 |= 0x2000;
    arg0->unk_18C0[arg1] = arg2;
    switch (arg1) {
    case 0:
        arg0->unk_18D0[0].unk_0 = *arg3;
        arg0->unk_1910[0] = *arg3;
        break;
    case 1:
        arg0->unk_18D0[1].unk_0 = *arg3;
        arg0->unk_1910[1] = *arg3;
        break;
    case 2:
        arg0->unk_18D0[2].unk_0 = *arg3;
        arg0->unk_1910[2] = *arg3;
        break;
    case 3:
        arg0->unk_18D0[3].unk_0 = *arg3;
        arg0->unk_1910[3] = *arg3;
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00125690", func_001269A0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00125690", func_00127040);
