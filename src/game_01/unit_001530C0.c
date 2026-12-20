#include "common.h"
#include "game_00/unit_0012DF10.h"
#include "game_01/scratchpad.h"
#include "game_00/unit_0013DE70.h"
#include "game_00/unit_0013BD60.h"

typedef struct Obj_001530C0 {
    /* 0x00 */ s32 unk_0;
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ s32 unk_8;
    /* 0x0C */ s32 unk_C;
    /* 0x10 */ u8 pad_10[8];
    /* 0x18 */ f32 unk_18;
} Obj_001530C0;

typedef struct Obj_001530C0_2 {
    /* 0x00 */ u8 pad_0[0x60];
    /* 0x60 */ Obj_001530C0 *unk_60;
} Obj_001530C0_2;

typedef struct Obj_001530C0_3 {
    /* 0x000 */ u8 pad_0[0x504];
    /* 0x504 */ Obj_001530C0_2 *unk_504;
} Obj_001530C0_3;

typedef struct Obj_00156460 {
    u8 pad_0[0x10];
    /* 0x10 */ Vec unk_10;
    /* 0x20 */ Vec unk_20;
    /* 0x30 */ Quad unk_30;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 counter;
    /* 0x4C */ u8 unk_4C;
} Obj_00156460;

f32 cosf(f32);

f32 sinf(f32);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_001530C0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_001535C0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_001537D0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_001541C0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_00154AC0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_00154C70);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_00154EF0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_001552F0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_001556C0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_001558A0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_00155CC0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_00155F90);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_001561B0);

void func_001562A0(Obj_001530C0_3 *arg0) {
    Obj_001530C0_2 *mid;
    Obj_001530C0 *in;

    arg0->unk_504->unk_60->unk_18 = 1.0f;
    mid = arg0->unk_504;
    in = mid->unk_60;
    mid->unk_60->unk_0 = func_0013DF50(in->unk_0, D_006A6D10[1], 0xB, in->unk_4, in->unk_C, in->unk_8);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_00156300);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_001563D0);

/* Moves the angles at 0x20 half of the way to those at 0x30 and loads the next ones from the
   scratchpad. Writes the direction of the angles to 0x10, then moves unk_40 a part of the way to
   1.0 (state 0) or 1.3 (state 1): unk_4C starts state 1, which lasts nine calls. */
void func_00156460(Obj_00156460 *o)
{
    Vec delta;
    f32 angleX;
    f32 angleY;
    f32 sinX;
    f32 sinY;
    f32 sinX2;
    f32 cosY;
    register Vec *to = &o->unk_30.vec0;
    register Vec *from = &o->unk_20;
    register Vec *out = &delta;

    asm {
        lqc2 vf1, 0(to)
        lqc2 vf2, 0(from)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
    func_0012E9A0(from, &delta, from, 0.5f);
    o->unk_30.unk_0 = SPR_QUAD->unk_0;

    angleX = 1.5707964f + o->unk_20.x; /* pi / 2 */
    angleY = o->unk_20.y;
    sinX = sinf(angleX);
    sinY = sinf(angleY);
    o->unk_10.x = sinY * sinX;
    o->unk_10.y = cosf(angleX);
    sinX2 = sinf(angleX);
    cosY = cosf(angleY);
    o->unk_10.z = cosY * sinX2;
    o->unk_10.x *= -0.2f;
    o->unk_10.y *= -0.125f;

    switch (o->unk_44) {
    case 0:
        o->unk_40 += 0.25f * (1.0f - o->unk_40);
        if (o->unk_4C != 0) {
            o->counter = 0;
            o->unk_44++;
        }
        break;
    case 1:
        o->unk_40 += 0.5f * (1.3f - o->unk_40);
        if (o->counter >= 8) {
            o->unk_4C = 0;
            o->unk_44--;
        } else {
            o->counter++;
        }
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_00156620);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001530C0", func_001568E0);
