#include "common.h"
#include "game_00/unit_0013A120.h"
#include "game_00/unit_0013B1F0.h"

extern "C" {

extern void *__nw__FUi(u32 size);

extern s32 D_0069C5D0;

void __dl__FPv(void *);

extern s32 D_0069C5B0;

typedef struct Sub_0013AFE0 {
    /* 0x00 */ f32 unk_0;
    /* 0x04 */ f32 unk_4;
    /* 0x08 */ f32 unk_8;
    /* 0x0C */ f32 unk_C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
} Sub_0013AFE0;

typedef struct Elem_0013AC90 {
    /* 0x00 */ Sub_0013AFE0 unk_0;
    /* 0x28 */ struct Elem_0013AC90 *next;
} Elem_0013AC90;

typedef struct Obj_0013A940 {
    u8 unk_0[0x3C];
    f32 unk_3C;
    s32 unk_40;
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
} Obj_0013A940;

class Obj_0013B0D0 {
public:
    virtual ~Obj_0013B0D0();
};

extern "C" void func_0013B0D0(Obj_0013B0D0 *arg0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0013A120", func_0013A120);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0013A120", func_0013A2E0);

Obj_0013A880 *func_0013A880(Obj_0013A880 *self, Obj_00135570 **head_a, Obj_00135570 **head_b)
{
    func_00135570(&self->unk_0, head_a, head_b);
    self->unk_0.unk_0 = &D_0069C5D0;
    self->unk_30 = 1.0f;
    self->unk_34 = 1.0f;
    self->unk_38 = 1.0f;
    self->unk_3C = 0.5f;
    self->unk_40 = 0.0f;
    self->unk_44 = 60.0f;
    self->unk_48 = 0.0f;
    self->unk_4C = 1.0f;
    return self;
}

Obj_0013A880 *func_0013A8E0(Obj_0013A880 *self, s16 flags) {
    if (self != 0) {
        self->unk_0.unk_0 = &D_0069C5D0;
        func_001355E0(&self->unk_0, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

s32 func_0013A940(Obj_0013A940 *arg0)
{
    switch (arg0->unk_40) {
    case 0:
        break;
    case 1:
        arg0->unk_48 += 1.0f;
        if (arg0->unk_48 >= arg0->unk_44) {
            arg0->unk_48 = arg0->unk_44;
            arg0->unk_40 = 0;
        }
        break;
    case 2:
        arg0->unk_48 -= 1.0f;
        if (arg0->unk_48 <= 0.0f) {
            arg0->unk_48 = 0.0f;
            arg0->unk_40 = 0;
        }
        break;
    case 3:
        arg0->unk_48 += 1.0f;
        if (arg0->unk_48 >= arg0->unk_44) {
            arg0->unk_48 = arg0->unk_44;
            arg0->unk_40 = 2;
        }
        break;
    }
    arg0->unk_3C = (arg0->unk_4C * arg0->unk_48) / arg0->unk_44;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0013A120", func_0013AA50);

Obj_0013AC50 *func_0013AC50(Obj_0013AC50 *self, Obj_00135570 **head_a, Obj_00135570 **head_b)
{
    func_00135570(&self->unk_0, head_a, head_b);
    self->unk_0.unk_0 = &D_0069C5B0;
    self->unk_24 = 0;
    return self;
}

// the destructor of the type func_0013AC50 constructs: frees the chain held at +0x24,
// runs the base teardown, then frees the object itself when the flag asks for it
Obj_0013AC50 *func_0013AC90(Obj_0013AC50 *self, s16 flags)
{
    Elem_0013AC90 *node;
    Elem_0013AC90 *next;

    if (self != 0) {
        self->unk_0.unk_0 = &D_0069C5B0;
        node = self->unk_24;
        self->unk_24 = 0;
        while (node != 0) {
            next = node->next;
            __dl__FPv(node);
            node = next;
        }
        func_001355E0(&self->unk_0, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

s32 func_0013AD30(void)
{
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0013A120", func_0013AD40);

/* Pushes a new 0x2C-byte node on the list headed at +0x24: the node takes a copy of
   the ten floats at src and links to the previous head. */
void func_0013AFE0(Obj_0013AC50 *self, Sub_0013AFE0 *src)
{
    Elem_0013AC90 *prev;

    prev = self->unk_24;
    self->unk_24 = (Elem_0013AC90 *)__nw__FUi(0x2C);
    self->unk_24->unk_0 = *src;
    self->unk_24->next = prev;
}

Obj_00135C70 *func_0013B080(void)
{
    Obj_00135C70 *obj;

    if ((obj = (Obj_00135C70 *)__nw__FUi(sizeof(Obj_00135C70))) != 0) {
        func_00135C70(obj, &D_006A6D00->unk_100, &D_006A6D00->unk_104[2]);
    }
    return obj;
}

void func_0013B0D0(Obj_0013B0D0 *arg0)
{
    delete arg0;
}

}
