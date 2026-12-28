#include "common.h"
#include "game_00/unit_0012DF10.h"
#include "game_01/scratchpad.h"
#include "game_00/unit_0013DE70.h"
#include "game_00/unit_0013BD60.h"
#include "mw_runtime.h"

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

typedef struct Obj_001561B0 {
    /* 0x000 */ u8 pad_0[0x160];
    /* 0x160 */ Quad unk_160;
} Obj_001561B0;

typedef struct Sub_001561B0 {
    /* 0x00 */ Quad unk_0;
    /* 0x10 */ Quad unk_10;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
} Sub_001561B0;

f32 func_0016B6B0(f32, f32);

void func_00164040();

/* Writes the block's first values: the quad at 0x70000BE0 of the scratchpad twice, two floats and
   three integers. */
static inline void inline_001561B0(Sub_001561B0 *p, f32 x, f32 y)
{
    p->unk_0 = *(Quad *)0x70000BE0;
    p->unk_10 = *(Quad *)0x70000BE0;
    p->unk_20 = x;
    p->unk_24 = y;
    p->unk_28 = 16;
    p->unk_2C = 3;
    p->unk_30 = 2;
}

/* Returns a random value between 1 / a and 1 / b. */
static inline f32 inline_001561B0_2(f32 a, f32 b)
{
    return func_0016B6B0(1.0f / a, 1.0f / b);
}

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

/* Allocates an object of 0x70 bytes; func_00164040 fills it from a block of parameters, so it is
   probably the constructor. The block starts with its first values, then takes the quad at
   +0x160 of arg0 and a random float between 1/6 and 1/4. */
void func_001561B0(Obj_001561B0 *arg0)
{
    Sub_001561B0 params;
    void *obj;
    f32 divisor = 6.0f;

    inline_001561B0(&params, 1.0f, 1.0f);

    params.unk_0 = arg0->unk_160;
    params.unk_10 = *(Quad *)0x70000BE0;
    params.unk_20 = 0.0f;
    params.unk_24 = inline_001561B0_2(divisor, 4.0f);
    params.unk_2C = 0;
    params.unk_30 = 0;
    params.unk_28 = 6;

    if ((obj = __nw__FUi(0x70)) != 0) {
        func_00164040(obj, &params);
    }
}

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
