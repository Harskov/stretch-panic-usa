#include "common.h"
#include "obj_006A6730.h"
#include "game_00/obj_006A6700.h"

#include "types.h"

typedef union Obj_00176730 {
    /* 0x00 */ u128 unk_0;
    /* 0x00 */ Vec vec0;
    /* 0x00 */ s32 i0[4];
} Obj_00176730;

extern s32 D_0069D080;

typedef struct Ent {
    void *unk_0;          /* 0x00 */
    u8 pad04[0x4C];      /* 0x04 */
    s32 unk50;           /* 0x50 */
    u8 pad54[0xC];       /* 0x54 */
    Obj_00176730 unk_60;         /* 0x60 */
    u8 pad70[0x40];      /* 0x70 */
    Quad unk_B0;          /* 0xB0 */
    f32 unkC0;           /* 0xC0 */
    f32 unkC4;           /* 0xC4 */
} Ent;

void func_00172DA0(Ent *, s32, s32);

void func_00172E80();

void __dl__FPv(void *);

typedef struct Obj_00176B40 {
    /* 0x00 */ s32 *unk_0;
    unsigned char unk_04[0x98];
    /* 0x9C */ void *unk_9C;
} Obj_00176B40;

extern s32 D_0069D050;

void __dla__FPv(void *);

void func_001319D0();

typedef struct Elem_00176C10 {
    /* 0x00 */ Quad unk_0;
    /* 0x10 */ Quad unk_10;
} Elem_00176C10;

typedef struct Obj_00176BB0 {
    u8 pad_0[0x94];
    s32 unk_94;
    u8 pad_98[4];
    /* 0x9C */ Elem_00176C10 *unk_9C;
    u8 pad_A0[0x20];
    s32 unk_C0;
    /* 0xC4 */ s32 unk_C4;
    s32 unk_C8;
} Obj_00176BB0;

typedef struct Obj_001767A0 {
    /* 0x00 */ u8 pad_0[0x50];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 pad_58[0x4];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ u8 pad_60[0x20];
    /* 0x80 */ Elem_006A6730 unk_80;
} Obj_001767A0;

/* pushes the object's 0x50-byte block onto the stack of D_006A6730 that unk_378 selects,
   calls func_00127040 with the three words func_00121C10 returns, then pops the block */
void func_001767A0(Obj_001767A0 *arg0)
{
    f32 f;
    Obj_006A6730 *p;
    Obj_006A6700 *v;

    f = arg0->unk_5C;
    func_00127840(D_006A6730, 0, 1, 2, 1, f);
    p = D_006A6730;
    p->cursor[p->unk_378][1] = arg0->unk_80;
    p->cursor[p->unk_378]++;
    p->unk_350 |= 0x100 << p->unk_378;
    v = func_00121C10(arg0->unk_54);
    func_00127040(D_006A6730, arg0->unk_50, v->unk_0, v->unk_4, 0, v->unk_8);
    p = D_006A6730;
    p->cursor[p->unk_378]--;
    p->unk_350 |= 0x100 << p->unk_378;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001767A0", func_001768B0);

void func_00176A00(void) {
    func_00127BA0(D_006A6730);
    func_00127BA0(D_006A6730);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001767A0", func_00176A30);

Obj_00176B40 *func_00176B40(Obj_00176B40 *self, s16 flags) {
    if (self != 0) {
        self->unk_0 = &D_0069D050;
        __dla__FPv(self->unk_9C);
        func_001319D0(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

s32 func_00176BB0(Obj_00176BB0 *o) {
    if (o->unk_C0 == 0) {
        if (o->unk_C8 != o->unk_94) {
            o->unk_C8 = o->unk_C8 + 1;
        }
    } else {
        if (o->unk_C8 != 0) {
            o->unk_C8 = o->unk_C8 - 1;
        } else if (o->unk_C0 == -1) {
            return 0;
        }
    }
    return 1;
}

/* Steps the index at +0xC4 back by one, wrapped with the mask (+0x94) - 1, so the
   count is probably a power of two; then fills that 32-byte entry with two quads. */
void func_00176C10(Obj_00176BB0 *o, Quad *a, Quad *b) {
    o->unk_C4 = (o->unk_C4 - 1) & (o->unk_94 - 1);
    o->unk_9C[o->unk_C4].unk_0 = *a;
    o->unk_9C[o->unk_C4].unk_10 = *b;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001767A0", func_00176C60);

void func_00176F30(void) {
}

void func_00176F40(void) {
}

int func_00176F50(void) {
    return 0;
}

void func_00176F60(void)
{
}

void func_00176F70(void)
{
}

Ent *func_00176F80(Ent *e, s32 a1, s32 a2, Quad *v1, Quad *v2, f32 f0, f32 f1)
{

    func_00172DA0(e, a1, 0);
    e->unk_0 = &D_0069D080;
    e->unk50 = a2;
    e->unk_60.unk_0 = v1->unk_0;
    e->unk_60.i0[3] = 0;
    e->unk_B0 = *v2;
    e->unkC0 = f0;
    e->unkC4 = f1;
    return e;
}

s32 **func_00177020(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069D080;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
