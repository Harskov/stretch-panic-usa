#include "common.h"

#include "game_00/obj_0012FB30.h"

typedef struct Obj_0012FF90 {
    u8 unk_0[8];
    Sub_0012FF90 *unk_8;
} Obj_0012FF90;

s32 func_0012FF90(Obj_0012FF90 *a, Vec *b)
{
    return func_0012E870(b, &a->unk_8->unk_0) <= a->unk_8->unk_14;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0012FF90", func_0012FFE0);
