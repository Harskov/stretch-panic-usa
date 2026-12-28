#include "common.h"
#include "game_00/unit_00134FD0.h"

extern s32 D_0069C6D0;

void __dl__FPv(void *);

extern s32 D_0069C6F0;

extern s32 D_0069C6B0;

extern s32 D_0069C690;

extern s32 D_0069C670;

extern s32 D_0069C540;

extern Obj_00135450 *D_006A6CF0;

void func_001318C0();

extern Obj_00135450 *D_006A6CF8;

void func_001319D0();

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00134FD0", func_00134FD0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00134FD0", func_00135190);

Obj_00135450 *func_00135450(Obj_00135450 *o, s32 arg1, void *arg2)
{
    func_001318C0(o, arg1, arg2);
    o->unk_0 = &D_0069C540;
    o->next = D_006A6CF0;
    o->prev = 0;
    D_006A6CF0 = o;
    if (o->next != 0) {
        o->next->prev = o;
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
        if (o->next != 0) {
            o->next->prev = o->prev;
        }
        if (o->prev != 0) {
            o->prev->next = o->next;
        } else {
            D_006A6CF0 = o->next;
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
    o->next_C = *o->unk_14;
    o->prev_10 = 0;
    *o->unk_14 = o;
    if (o->next_C != 0) {
        o->next_C->prev_10 = o;
    }
    o->next_18 = *o->unk_20;
    o->prev_1C = 0;
    *o->unk_20 = o;
    if (o->next_18 != 0) {
        o->next_18->prev_1C = o;
    }
    return o;
}

/* the destructor matching func_00135570: unlinks the object from both lists it
   joined there, then frees it when the flag argument is positive */
Obj_00135570 *func_001355E0(Obj_00135570 *o, s16 flags)
{
    if (o != 0) {
        o->unk_0 = &D_0069C6F0;
        if (o->next_C != 0) {
            o->next_C->prev_10 = o->prev_10;
        }
        if (o->prev_10 != 0) {
            o->prev_10->next_C = o->next_C;
        } else {
            *o->unk_14 = o->next_C;
        }
        if (o->next_18 != 0) {
            o->next_18->prev_1C = o->prev_1C;
        }
        if (o->prev_1C != 0) {
            o->prev_1C->next_18 = o->next_18;
        } else {
            *o->unk_20 = o->next_18;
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
