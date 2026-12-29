#include "common.h"
#include "obj_006A6730.h"
#include "game_00/unit_0012C810.h"
#include "vec.h"
#include "game_01/pool70.h"

typedef struct Slot {
    u8 unk_00;
    u8 unk_01[0x3F];
} Slot;

typedef struct Obj {
    /* 0x00 */ s32 *unk_0;
    u8 unk_04[0x4C];
    /* 0x50 */ u8 unk_50;
    u8 unk_51[3];
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 counter;
    u8 unk_68[8];
    Slot unk_70[8];
} Obj;

typedef struct Slot_00157650 {
    unsigned char unk_00[0x40];
} Slot_00157650;

void func_00157920(Obj270 *p, s32 i);

extern s32 D_0069C910;

void func_00172E80();

void __dl__FPv(void *);

extern s32 D_0069C940;

extern s32 D_0069C970;

void func_00157690(Obj *arg0);

void func_001578C0(Obj270 *p, int i);

typedef struct Obj_00156B40 {
    u8 unk_0[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    u8 unk_1C[0x40];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
} Obj_00156B40;

extern Vec D_006B3890;

extern Vec D_006B38A0;

f32 cosf(f32);

f32 sinf(f32);


void func_00172DA0();

typedef struct Obj_001574B0 {
    /* 0x00 */ f32 unk_0;
    /* 0x04 */ f32 unk_4;
    /* 0x08 */ f32 unk_8;
    /* 0x0C */ s32 unk_C;
} Obj_001574B0;

typedef struct Obj_001571D0 {
    u8 pad_0[0x10];
    /* 0x10 */ Vec unk_10;
    u8 pad_20[0x38];
    /* 0x58 */ f32 unk_58;
    u8 pad_5C[4];
    /* 0x60 */ f32 unk_60;
    u8 pad_64[4];
    /* 0x68 */ f32 unk_68;
} Obj_001571D0;

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001569A0", func_001569A0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001569A0", func_00156A70);

/* Probably emits a quad of four corners around the object's position at +0x10:
   the two global vectors are scaled by half of +0x5C and added or subtracted per corner. */
void func_00156B40(Obj_00156B40 *arg0)
{
    Vec scaled0;
    Vec scaled1;

    inline_00156B40_4(&scaled0, &D_006B3890, 0.5f * arg0->unk_5C);
    inline_00156B40_4(&scaled1, &D_006B38A0, 0.5f * arg0->unk_5C);

    func_001250F0(D_006A6730, 4);

    inline_00156B40_3(D_006A6730, 0.5f, 0.5f, 0.5f, arg0->unk_60);

    inline_00156B40(D_006A6730, 0.0f, 1.0f);
    inline_00156B40_2(D_006A6730,
                      arg0->unk_10 + (scaled0.x + scaled1.x),
                      arg0->unk_14 + (scaled0.y + scaled1.y),
                      arg0->unk_18 + (scaled0.z + scaled1.z));

    inline_00156B40(D_006A6730, 0.0f, 0.0f);
    inline_00156B40_2(D_006A6730,
                      arg0->unk_10 + (scaled0.x - scaled1.x),
                      arg0->unk_14 + (scaled0.y - scaled1.y),
                      arg0->unk_18 + (scaled0.z - scaled1.z));

    inline_00156B40(D_006A6730, 1.0f, 1.0f);
    inline_00156B40_2(D_006A6730,
                      arg0->unk_10 + (-scaled0.x + scaled1.x),
                      arg0->unk_14 + (-scaled0.y + scaled1.y),
                      arg0->unk_18 + (-scaled0.z + scaled1.z));

    inline_00156B40(D_006A6730, 1.0f, 0.0f);
    inline_00156B40_2(D_006A6730,
                      arg0->unk_10 + (-scaled0.x - scaled1.x),
                      arg0->unk_14 + (-scaled0.y - scaled1.y),
                      arg0->unk_18 + (-scaled0.z - scaled1.z));

    func_00125260(D_006A6730);
}

s32 **func_00156DC0(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069C910;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

void func_00156E20(void) {
}

void func_00156E30(void) {
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001569A0", func_00156E40);

s32 **func_00157010(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069C940;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001569A0", func_00157070);

/* Draws four corners around the point at +0x10. The angle at +0x58 sets the
   two axes before the matrix at cursor[1] transforms them. */
void func_001571D0(Obj_001571D0 *p)
{
    Vec axis0;
    Vec axis1;

    inline_00157920(&axis0, cosf(p->unk_58), sinf(p->unk_58), 0.0f, 0.0f);
    inline_00157920(&axis1, -axis0.y, axis0.x, 0.0f, 0.0f);
    func_0012C950(D_006A6730->cursor[1]->unk_0.v0, &axis0);
    func_0012C950(D_006A6730->cursor[1]->unk_0.v0, &axis1);
    inline_00156B40_4(&axis0, &axis0, p->unk_60);
    inline_00156B40_4(&axis1, &axis1, p->unk_60);

    func_001250F0(D_006A6730, 4);
    inline_00156B40_3(D_006A6730, 0.5f, 0.5f, 0.5f, 0.3f * p->unk_68);

    inline_00156B40(D_006A6730, 1.0f, 0.0f);
    inline_00156B40_2(D_006A6730,
                      p->unk_10.x + (-axis0.x - axis1.x),
                      p->unk_10.y + (-axis0.y - axis1.y),
                      p->unk_10.z + (-axis0.z - axis1.z));

    inline_00156B40(D_006A6730, 1.0f, 1.0f);
    inline_00156B40_2(D_006A6730,
                      p->unk_10.x + (-axis0.x + axis1.x),
                      p->unk_10.y + (-axis0.y + axis1.y),
                      p->unk_10.z + (-axis0.z + axis1.z));

    inline_00156B40(D_006A6730, 0.0f, 0.0f);
    inline_00156B40_2(D_006A6730,
                      p->unk_10.x + (axis0.x - axis1.x),
                      p->unk_10.y + (axis0.y - axis1.y),
                      p->unk_10.z + (axis0.z - axis1.z));

    inline_00156B40(D_006A6730, 0.0f, 1.0f);
    inline_00156B40_2(D_006A6730,
                      p->unk_10.x + (axis0.x + axis1.x),
                      p->unk_10.y + (axis0.y + axis1.y),
                      p->unk_10.z + (axis0.z + axis1.z));

    func_00125260(D_006A6730);
}

Obj *func_001574B0(Obj *arg0, Obj_001574B0 *arg1)
{
    s32 i;

    func_00172DA0(arg0, 0x4B, 0);
    arg0->unk_0 = &D_0069C970;
    arg0->unk_50 = 0;
    arg0->unk_54 = arg1->unk_0;
    arg0->unk_58 = arg1->unk_4;
    arg0->unk_5C = arg1->unk_8;
    arg0->unk_60 = arg1->unk_C;
    arg0->counter = 0;
    for (i = 0; i < 8; i++) {
        arg0->unk_70[i].unk_00 = 0;
    }
    return arg0;
}

/* Steps every in-use slot once; when the count at +0x64 reaches the limit at +0x60,
   func_00157690 runs first and the count restarts. Obj and Obj270 are two views of the
   slot array's owner, and the call passes the one the callee is declared with. */
s32 func_00157550(Obj *arg0)
{
    s32 i;

    if (arg0->counter >= arg0->unk_60) {
        func_00157690(arg0);
        arg0->counter = 0;
    }
    for (i = 0; i < 8; i++) {
        if (arg0->unk_70[i].unk_00 != 0) {
            func_001578C0((Obj270 *)arg0, i);
        }
    }
    arg0->counter++;
    return 1;
}

void func_001575E0(Obj270 *p)
{
    s32 i;

    if (p->unk_50 != 0) {
        for (i = 0; i < 8; i++) {
            if (p->unk_70[i].unk_0 != 0) {
                func_00157920(p, i);
            }
        }
    }
}

int func_00157650(Slot_00157650 *s) {
    int i;

    for (i = 0; i < 8; i++) {
        if (s->unk_00[0x70] == 0) {
            return i;
        }
        s++;
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001569A0", func_00157690);

void func_001578C0(Obj270 *p, int i) {
    p->unk_70[i].unk_20 += p->unk_70[i].unk_24;
    p->unk_70[i].unk_28 += p->unk_70[i].unk_2C;
    p->unk_70[i].unk_30 += p->unk_70[i].unk_34;
    if (p->unk_70[i].unk_30 < 0.0f) {
        p->unk_70[i].unk_0 = 0;
    }
}

/* Emits a square of four corners around slot i, whose centre is the owner's position at +0x10
   plus the slot's vector at +0x10. The square's two half-sides are turned by the slot's angle at
   +0x28, put through the matrix at cursor[1] of D_006A6730 and scaled by +0x20 times +0x54. */
void func_00157920(Obj270 *p, s32 i)
{
    Vec axis0;
    Vec axis1;
    Vec centre;

    inline_00157920(&axis0, cosf(p->unk_70[i].unk_28), sinf(p->unk_70[i].unk_28), 0.0f, 0.0f);
    inline_00157920(&axis1, -axis0.y, axis0.x, 0.0f, 0.0f);
    func_0012C950(D_006A6730->cursor[1]->unk_0.v0, &axis0);
    func_0012C950(D_006A6730->cursor[1]->unk_0.v0, &axis1);
    inline_00156B40_4(&axis0, &axis0, p->unk_70[i].unk_20 * p->unk_54);
    inline_00156B40_4(&axis1, &axis1, p->unk_70[i].unk_20 * p->unk_54);
    inline_00157920_2(&centre, &p->unk_10, &p->unk_70[i].unk_10);

    func_001250F0(D_006A6730, 4);

    inline_00156B40_3(D_006A6730, 0.6f, 0.5f, 0.5f, p->unk_70[i].unk_30 * p->unk_58);

    inline_00156B40(D_006A6730, 1.0f, 0.0f);
    inline_00156B40_2(D_006A6730,
                      centre.x + (-axis0.x - axis1.x),
                      centre.y + (-axis0.y - axis1.y),
                      centre.z + (-axis0.z - axis1.z));

    inline_00156B40(D_006A6730, 1.0f, 1.0f);
    inline_00156B40_2(D_006A6730,
                      centre.x + (-axis0.x + axis1.x),
                      centre.y + (-axis0.y + axis1.y),
                      centre.z + (-axis0.z + axis1.z));

    inline_00156B40(D_006A6730, 0.0f, 0.0f);
    inline_00156B40_2(D_006A6730,
                      centre.x + (axis0.x - axis1.x),
                      centre.y + (axis0.y - axis1.y),
                      centre.z + (axis0.z - axis1.z));

    inline_00156B40(D_006A6730, 0.0f, 1.0f);
    inline_00156B40_2(D_006A6730,
                      centre.x + (axis0.x + axis1.x),
                      centre.y + (axis0.y + axis1.y),
                      centre.z + (axis0.z + axis1.z));

    func_00125260(D_006A6730);
}

s32 **func_00157C60(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069C970;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
