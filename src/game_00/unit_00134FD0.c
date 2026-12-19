#include "common.h"

extern s32 D_0069C6D0;

void __dl__FPv(void *);

extern s32 D_0069C6F0;

typedef struct Obj_00135570 {
    /* 0x00 */ void *unk_0;
    /* 0x04 */ u8 pad_4[8];
    /* 0x0C */ struct Obj_00135570 *link_C;
    /* 0x10 */ struct Obj_00135570 *link_10;
    /* 0x14 */ struct Obj_00135570 **unk_14;
    /* 0x18 */ struct Obj_00135570 *link_18;
    /* 0x1C */ struct Obj_00135570 *link_1C;
    /* 0x20 */ struct Obj_00135570 **unk_20;
} Obj_00135570;

Obj_00135570 *func_001355E0(Obj_00135570 *o, s16 flags);

typedef struct Obj_00135C70 {
    /* 0x00 */ Obj_00135570 unk_0;
    /* 0x24 */ u8 pad_24[0xC];
    /* 0x30 */ Vec unk_30;
    /* 0x40 */ f32 unk_40;
} Obj_00135C70;

typedef struct Obj_00136440 {
    /* 0x00 */ Obj_00135570 unk_0;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
} Obj_00136440;

typedef struct Obj_001368A0 {
    /* 0x00 */ Obj_00135570 unk_0;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
} Obj_001368A0;

extern s32 D_0069C6B0;

extern s32 D_0069C690;

extern s32 D_0069C670;

extern s32 D_0069C540;

typedef struct Obj_00135450 {
    /* 0x00 */ void *unk_0;
    /* 0x04 */ u8 pad_4[0x8C];
    /* 0x90 */ struct Obj_00135450 *link_90;
    /* 0x94 */ struct Obj_00135450 *link_94;
} Obj_00135450;

extern Obj_00135450 *D_006A6CF0;

void func_001318C0();

typedef struct Obj_00135770 {
    /* 0x00 */ Obj_00135570 unk_0;
    /* 0x24 */ u8 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
} Obj_00135770;

extern Obj_00135450 *D_006A6CF8;

void func_001319D0();

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00134FD0", func_00134FD0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00134FD0", func_00135190);

Obj_00135450 *func_00135450(Obj_00135450 *o, s32 arg1, void *arg2)
{
    func_001318C0(o, arg1, arg2);
    o->unk_0 = &D_0069C540;
    o->link_90 = D_006A6CF0;
    o->link_94 = 0;
    D_006A6CF0 = o;
    if (o->link_90 != 0) {
        o->link_90->link_94 = o;
    }
    return o;
}

/* the destructor matching func_00135450: unlinks the object from the list headed by D_006A6CF0 */
Obj_00135450 *func_001354B0(Obj_00135450 *o, s16 flags)
{
    if (o != 0) {
        o->unk_0 = &D_0069C540;
        if (D_006A6CF8 == o) {
            D_006A6CF8 = 0;
        }
        if (o->link_90 != 0) {
            o->link_90->link_94 = o->link_94;
        }
        if (o->link_94 != 0) {
            o->link_94->link_90 = o->link_90;
        } else {
            D_006A6CF0 = o->link_90;
        }
        func_001319D0(o, 0);
        if (flags > 0) {
            __dl__FPv(o);
        }
    }
    return o;
}

Obj_00135570 *func_00135570(Obj_00135570 *o, Obj_00135570 **head_a, Obj_00135570 **head_b)
{
    o->unk_0 = &D_0069C6F0;
    o->unk_14 = head_a;
    o->unk_20 = head_b;
    o->link_C = *o->unk_14;
    o->link_10 = 0;
    *o->unk_14 = o;
    if (o->link_C != 0) {
        o->link_C->link_10 = o;
    }
    o->link_18 = *o->unk_20;
    o->link_1C = 0;
    *o->unk_20 = o;
    if (o->link_18 != 0) {
        o->link_18->link_1C = o;
    }
    return o;
}

/* the destructor matching func_00135570: unlinks the object from both lists it
   joined there, then frees it when the flag argument is positive */
Obj_00135570 *func_001355E0(Obj_00135570 *o, s16 flags)
{
    if (o != 0) {
        o->unk_0 = &D_0069C6F0;
        if (o->link_C != 0) {
            o->link_C->link_10 = o->link_10;
        }
        if (o->link_10 != 0) {
            o->link_10->link_C = o->link_C;
        } else {
            *o->unk_14 = o->link_C;
        }
        if (o->link_18 != 0) {
            o->link_18->link_1C = o->link_1C;
        }
        if (o->link_1C != 0) {
            o->link_1C->link_18 = o->link_18;
        } else {
            *o->unk_20 = o->link_18;
        }
        if (flags > 0) {
            __dl__FPv(o);
        }
    }
    return o;
}

Obj_00135770 *func_001356A0(Obj_00135770 *self, Obj_00135570 **head_a, Obj_00135570 **head_b)
{
    func_00135570(&self->unk_0, head_a, head_b);
    self->unk_0.unk_0 = &D_0069C6D0;
    self->unk_24 = 0;
    self->unk_28 = 1.0f;
    self->unk_2C = 0.5f;
    self->unk_30 = 1.0f;
    self->unk_34 = 1.0f;
    self->unk_38 = 0.5f;
    self->unk_3C = 1.0f;
    self->unk_40 = 0.25f;
    self->unk_44 = 1.0f;
    return self;
}

Obj_00135770 *func_00135710(Obj_00135770 *self, s16 flags)
{
    if (self != 0) {
        self->unk_0.unk_0 = &D_0069C6D0;
        func_001355E0(&self->unk_0, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* moves the three floats at +0x34 toward the three at +0x28 by the fraction at +0x44 */
s32 func_00135770(Obj_00135770 *o)
{
    o->unk_34 += o->unk_44 * (o->unk_28 - o->unk_34);
    o->unk_38 += o->unk_44 * (o->unk_2C - o->unk_38);
    o->unk_3C += o->unk_44 * (o->unk_30 - o->unk_3C);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00134FD0", func_001357D0);

Obj_00135C70 *func_00135C70(Obj_00135C70 *self, Obj_00135570 **head_a, Obj_00135570 **head_b)
{
    func_00135570(&self->unk_0, head_a, head_b);
    self->unk_0.unk_0 = &D_0069C6B0;
    self->unk_30.x = 0.0f;
    self->unk_30.y = 0.0f;
    self->unk_30.z = 0.0f;
    self->unk_30.w = 0.0f;
    self->unk_40 = 0.375f;
    return self;
}

Obj_00135C70 *func_00135CC0(Obj_00135C70 *self, s16 flags)
{
    if (self != 0) {
        self->unk_0.unk_0 = &D_0069C6B0;
        func_001355E0(&self->unk_0, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

s32 func_00135D20(void)
{
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00134FD0", func_00135D30);

Obj_00136440 *func_00136440(Obj_00136440 *self, Obj_00135570 **head_a, Obj_00135570 **head_b)
{
    func_00135570(&self->unk_0, head_a, head_b);
    self->unk_0.unk_0 = &D_0069C690;
    self->unk_24 = 0;
    self->unk_28 = 60.0f;
    self->unk_2C = 0.0f;
    self->unk_34 = 0.75f;
    return self;
}

Obj_00136440 *func_00136490(Obj_00136440 *self, s16 flags)
{
    if (self != 0) {
        self->unk_0.unk_0 = &D_0069C690;
        func_001355E0(&self->unk_0, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00134FD0", func_001364F0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00134FD0", func_001365F0);

Obj_001368A0 *func_001368A0(Obj_001368A0 *self, Obj_00135570 **head_a, Obj_00135570 **head_b)
{
    func_00135570(&self->unk_0, head_a, head_b);
    self->unk_0.unk_0 = &D_0069C670;
    self->unk_24 = 0;
    self->unk_28 = 60.0f;
    self->unk_2C = 0.0f;
    return self;
}

Obj_001368A0 *func_001368F0(Obj_001368A0 *self, s16 flags)
{
    if (self != 0) {
        self->unk_0.unk_0 = &D_0069C670;
        func_001355E0(&self->unk_0, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00134FD0", func_00136950);
