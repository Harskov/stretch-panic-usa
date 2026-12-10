#include "common.h"

class Obj_00149518 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3(f32, f32, f32);
};

typedef struct Obj_0014954C {
    /* 0x000 */ u8 pad_0[0x2E4];
    /* 0x2E4 */ s32 unk_2E4;
} Obj_0014954C;

typedef struct Obj_00149598 {
    /* 0x00 */ u8 pad_0[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 pad_50[0x8];
    /* 0x58 */ f32 unk_58;
} Obj_00149598;

typedef struct Obj_00149580 {
    /* 0x00 */ u8 pad_0[0x60];
    /* 0x60 */ Obj_00149598 *unk_60;
} Obj_00149580;

typedef struct Obj_006A6D10 {
    /* 0x0 */ u8 pad_0[0x4];
    /* 0x4 */ s32 unk_4;
} Obj_006A6D10;

typedef struct Obj_001494C0 {
    /* 0x000 */ u8 pad_0[0x60];
    /* 0x060 */ s32 unk_60;
    /* 0x064 */ u8 pad_64[0x54];
    /* 0x0B8 */ f32 unk_B8;
    /* 0x0BC */ u8 pad_BC[0x8C];
    /* 0x148 */ Obj_00149518 *unk_148;
    /* 0x14C */ u8 pad_14C[0x214];
    /* 0x360 */ u8 unk_360;
    /* 0x361 */ u8 pad_361[0x3];
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ u8 pad_368[0x4];
    /* 0x36C */ s32 unk_36C;
    /* 0x370 */ s32 unk_370;
    /* 0x374 */ u8 pad_374[0x4];
    /* 0x378 */ s32 unk_378;
    /* 0x37C */ u8 pad_37C[0x8];
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ u8 pad_388[0x4];
    /* 0x38C */ f32 unk_38C;
    /* 0x390 */ u8 unk_390;
    /* 0x391 */ u8 pad_391[0xDF];
    /* 0x470 */ s32 unk_470;
    /* 0x474 */ u8 pad_474[0xD0];
    /* 0x544 */ Obj_0014954C *unk_544;
    /* 0x548 */ u8 pad_548[0x24];
    /* 0x56C */ Obj_00149580 *unk_56C;
} Obj_001494C0;

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_00147F60);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_00148220);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_00148890);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_00148DB0);

extern "C" {
extern s32 D_00555DC0[];
extern Obj_006A6D10 *D_006A6D10;
s32 func_0013DF50(s32, s32, s32, s32, s32, s32);
s32 func_0014E120(Obj_001494C0 *);
void func_0014DDF0(Obj_001494C0 *);
void func_001494C0(Obj_001494C0 *o);
}

/* Steps the state at 0x370 (state 0 sets up once and advances), then picks the
   value at 0x364 from the flag word at 0x60 unless func_0014E120 reports otherwise. */
void func_001494C0(Obj_001494C0 *o)
{
    Obj_00149580 *sub;
    s32 flags;

    switch (o->unk_370) {
    case 0:
        o->unk_378 |= 0x19;
        o->unk_378 &= ~6;
        o->unk_148->m3(0.5f, 0.5f, 0.5f);
        o->unk_384 = 4;
        o->unk_38C = 0.5f;
        o->unk_390 = 1;
        o->unk_544->unk_2E4 |= 2;
        o->unk_360 = 0;
        if (D_00555DC0[o->unk_470 & 7] != -1) {
            o->unk_56C->unk_60->unk_58 = 0.8f;
            sub = o->unk_56C;
            sub->unk_60->unk_40 = func_0013DF50(sub->unk_60->unk_40, D_006A6D10->unk_4,
                                                D_00555DC0[o->unk_470 & 7], sub->unk_60->unk_44,
                                                sub->unk_60->unk_4C, sub->unk_60->unk_48);
        }
        o->unk_470++;
        o->unk_370++;
        break;
    case 1:
        if (o->unk_60 & 1)
            o->unk_364 = o->unk_36C;
        break;
    }

    if (func_0014E120(o) != 0)
        return;

    flags = o->unk_60;
    if (flags & 8) {
        o->unk_364 = 0x12;
        return;
    }
    if (flags & 0x20) {
        o->unk_364 = 0x13;
        return;
    }
    if (!(flags & 2))
        o->unk_364 = 0xA;
    func_0014DDF0(o);
    if (o->unk_B8 >= 100.0f)
        o->unk_364 = 0x14;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_001496C0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_00149B50);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_0014A220);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_0014A420);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_0014A620);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_0014AA80);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_00147F60", func_0014AC30);
