#include "common.h"
#include "obj_006A6730.h"

extern s32 D_0062FEA0;

extern Vec D_00601A80[];

void func_0016FA40(void);

void func_00170CD0(s32 arg0, s32 arg1, s32 arg2, f32 arg3);

void func_00170E00(s32 arg0, s32 arg1, s32 arg2, f32 arg3);

void func_00170F30(s32 arg0, s32 arg1, s32 arg2, f32 arg3);

void func_00171070(s32 arg0, s32 arg1, s32 arg2, f32 arg3);

void func_00170BE0(void) {
    func_00125D20(D_006A6730, 0, &D_0062FEA0);
}

Vec *func_00170C00(s32 arg0)
{
    return &D_00601A80[arg0];
}

/* Calls one of four functions by arg2, each with its own constant in arg2's place;
   0 does nothing, and any other value calls func_0016FA40. */
void func_00170C20(s32 arg0, s32 arg1, s32 arg2, f32 arg3)
{
    switch (arg2) {
    case 0:
        break;
    case 1:
        func_00170CD0(arg0, arg1, 0x10, arg3);
        break;
    case 2:
        func_00170E00(arg0, arg1, 0x10, arg3);
        break;
    case 3:
        func_00170F30(arg0, arg1, 0x20, arg3);
        break;
    case 4:
        func_00171070(arg0, arg1, 8, arg3);
        break;
    default:
        func_0016FA40();
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00170CD0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00170E00);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00170F30);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00171070);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_001710D0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_001711B0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00171260);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00171320);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00171510);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00171760);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00171960);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00171B90);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00171CC0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00170BE0", func_00171DF0);
