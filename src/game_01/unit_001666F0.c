#include "common.h"
#include "obj_006A6730.h"
#include "game_00/unit_0012C810.h"
#include "game_00/unit_00134FD0.h"

typedef struct Obj {
    unsigned char unk_00[0xA8];
    float unk_A8;
    /* 0xAC */ int unk_AC;
    unsigned char unk_B0[0x30];
    float unk_E0;
    float unk_E4;
    float unk_E8;
    int unk_EC;
} Obj;

typedef struct Obj_00167180 Obj_00167180;

struct Obj_00167180 {
    /* 0x00 */ Obj_00135450 unk_0;
    u8 pad_98[0x8];
    /* 0xA0 */ Obj_00167180 *link_A0;
    /* 0xA4 */ Obj_00167180 *link_A4;
    /* 0xA8 */ Obj_00167180 *link_A8;
    /* 0xAC */ Obj_00167180 *link_AC;
};

extern s32 D_0069CCD0;

extern s32 D_0069CCA0;

void func_00172E80();

void __dl__FPv(void *);

extern Elem_006A6730 D_005C1370;

extern s32 D_005A5660;

void func_00167810(s32, s32, s32);

typedef struct Sub_001666F0 {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} Sub_001666F0;

typedef struct Obj_001666F0 {
    u8 pad_0[0x50];
    /* 0x50 */ Elem_006A6730 unk_50;
    u8 pad_A0[0x4];
    /* 0xA4 */ f32 unk_A4;
    u8 pad_A8[0x8];
    /* 0xB0 */ f32 unk_B0;
    u8 pad_B4[0xC];
    /* 0xC0 */ f32 unk_C0;
    u8 pad_C4[0x2C];
    /* 0xF0 */ f32 unk_F0;
    u8 pad_F4[0x8];
    /* 0xFC */ f32 unk_FC;
    /* 0x100 */ Sub_001666F0 unk_100[32];
} Obj_001666F0;

void func_001668D0(Obj_001666F0 *o);

f32 func_001152E0(f32 x);

void func_001669A0(Obj_001666F0 *o);

typedef struct Sub_00167D68 {
    /* 0x00 */ Quad unk_0;
    /* 0x10 */ Quad unk_10;
} Sub_00167D68;

typedef struct Obj_00167D4C {
    /* 0x00 */ s32 *unk_0;
    /* 0x04 */ s32 unk_4;
    u8 pad_8[0x8];
    /* 0x10 */ Sub_00167D68 unk_10;
    /* 0x30 */ Sub_00167D68 *unk_30;
    u8 pad_34[0xC];
} Obj_00167D4C;

typedef struct Obj_00167DA0 {
    /* 0x00 */ s32 *unk_0;
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ Obj_00167D4C **unk_8;
} Obj_00167DA0;

typedef struct Obj_00167BB0 {
    /* 0x000 */ s32 *unk_0;
    u8 pad_4[0xC];
    /* 0x010 */ Quad unk_10;
    u8 pad_20[0x10];
    /* 0x030 */ Quad unk_30;
    u8 pad_40[0x10];
    /* 0x050 */ f32 unk_50;
    u8 pad_54[0x10];
    /* 0x064 */ s32 unk_64;
    /* 0x068 */ s32 unk_68;
    u8 pad_6C[0x24];
    /* 0x090 */ s32 unk_90;
    /* 0x094 */ s32 unk_94;
    /* 0x098 */ u8 unk_98;
    u8 pad_99[0x3];
    /* 0x09C */ s32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ f32 unk_A8;
    /* 0x0AC */ f32 unk_AC;
    /* 0x0B0 */ u8 unk_B0;
    u8 pad_B1[0x1F];
    /* 0x0D0 */ f32 unk_D0;
    /* 0x0D4 */ f32 unk_D4;
    /* 0x0D8 */ f32 unk_D8;
    /* 0x0DC */ f32 unk_DC;
    /* 0x0E0 */ f32 unk_E0;
    /* 0x0E4 */ f32 unk_E4;
    /* 0x0E8 */ f32 unk_E8;
    u8 pad_EC[0x4];
    /* 0x0F0 */ Sub_00167D68 unk_F0;
    /* 0x110 */ Obj_00167DA0 *unk_110;
    /* 0x114 */ Obj_00167D4C *unk_114;
    /* 0x118 */ s32 unk_118;
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ f32 unk_120;
} Obj_00167BB0;

extern s32 D_0069C300;

extern s32 D_0069C330;

extern s32 D_0069C480;

extern s32 D_0069C4E0;

extern s32 D_0069CD10;

void func_001318C0(void *, s32, s32);

f32 func_0016B6B0(f32, f32);

void * __nw__FUi(u32);

/* Steps the 32 entries: each third value is func_001152E0 of minus the first squared,
   offset and scaled by the object; the first advances by the second times +0xB0 and
   wraps back to -2 once past 2. */
int func_001666F0(Obj_001666F0 *o)
{
    int i;

    func_001668D0(o);
    for (i = 0; i < 32; i++) {
        o->unk_100[i].z = o->unk_FC * (o->unk_F0 + func_001152E0(-1.0f * (o->unk_100[i].x * o->unk_100[i].x)));
        o->unk_100[i].x = o->unk_100[i].x + o->unk_100[i].y * o->unk_B0;
        if (o->unk_100[i].x > 2.0f) {
            o->unk_100[i].x = -2.0f;
        }
    }
    o->unk_A4 += o->unk_C0;
    return 1;
}

/* Probably a push/pop around func_001669A0: the object's 0x50-byte block is copied above
   the entry D_006A6730 indexes by +0x378, that entry advanced, passed with +0xA4 to
   func_0012D9E0, then stepped back; each change sets the index's bit (0x100 << i) in +0x350. */
void func_001667C0(Obj_001666F0 *o)
{
    inline_0013E530(D_006A6730, &o->unk_50);

    inline_001667C0(D_006A6730, o->unk_A4);

    func_001669A0(o);

    inline_0013E530_2(D_006A6730);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001666F0", func_001668D0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001666F0", func_001669A0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001666F0", func_00166C20);

s32 **func_00166D30(s32 **self, s16 flags) {
    if (self != 0) {
        *self = &D_0069CCA0;
        func_00172E80(self, 0);
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

int func_00166D90(Obj *o) {
    int old;

    o->unk_E0 += o->unk_A8;
    o->unk_E4 += o->unk_E8;
    if (o->unk_E4 < 0.0f) {
        o->unk_E4 = 0.0f;
    }
    old = o->unk_EC;
    o->unk_EC = old + 1;
    return old < o->unk_AC;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001666F0", func_00166DE0);

Obj_00167180 *func_00167180(Obj_00167180 *arg0, s32 arg1, Obj_00167180 *arg2)
{
    func_00135450(&arg0->unk_0, arg1, arg2);
    arg0->unk_0.unk_0 = &D_0069CCD0;
    arg0->link_A8 = arg2;
    if (arg0->link_A8 != 0) {
        arg0->link_A0 = arg0->link_A8->link_AC;
        arg0->link_A8->link_AC = arg0;
        if (arg0->link_A0 != 0) {
            arg0->link_A0->link_A4 = arg0;
        }
    } else {
        arg0->link_A0 = 0;
    }
    arg0->link_A4 = 0;
    arg0->link_AC = 0;
    return arg0;
}

/* the destructor paired with func_00167180: unhooks the object from its owner's list and
   from its neighbours, runs the base teardown, then frees it when asked to */
Obj_00167180 *func_00167200(Obj_00167180 *arg0, s16 arg1)
{
    if (arg0 != 0) {
        arg0->unk_0.unk_0 = &D_0069CCD0;
        if (arg0->link_A4 == 0) {
            if (arg0->link_A8 != 0) {
                arg0->link_A8->link_AC = arg0->link_A0;
            }
        }
        if (arg0->link_A0 != 0) {
            arg0->link_A0->link_A4 = arg0->link_A4;
        }
        if (arg0->link_A4 != 0) {
            arg0->link_A4->link_A0 = arg0->link_A0;
        }
        func_001354B0(&arg0->unk_0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001666F0", func_001672B0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001666F0", func_001673C0);

/* copies the five-quad block at D_005C1370 into the object, sets bit 0x4000 of its word at +0x350,
   then hands the object to func_00125D20 before passing the arguments on to func_00167810 */
void func_00167760(s32 arg0, s32 arg1, s32 arg2)
{
    Obj_006A6730 *obj;

    obj = D_006A6730;
    obj->unk_16C0 = D_005C1370;
    obj->flags_350 |= 0x4000;
    func_00125D20(D_006A6730, 0, &D_005A5660);
    func_00167810(arg0, arg1, arg2);
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001666F0", func_00167810);

/* probably an inlined C++ constructor: the object and the two it allocates each get
   two table pointers in turn, a base's and then their own */
Obj_00167BB0 *func_00167BB0(Obj_00167BB0 *arg0, Quad *arg1, Quad *arg2, f32 arg3, s32 arg4, s32 arg5, u8 arg6)
{
    // !FAKE: the object pointer lives in a stack slot, reloaded before each use; only a volatile local reproduces it
    Obj_00167BB0 * volatile self = arg0;
    Obj_00167D4C *p;
    Obj_00167DA0 *q;

    func_001318C0(self, 0x1F, 0);
    self->unk_0 = &D_0069CD10;
    self->unk_10 = *arg1;
    self->unk_30 = *arg2;
    self->unk_50 = -0.05f;
    if (arg5 != 0) {
        self->unk_64 = 4;
    } else {
        self->unk_64 = 0;
    }
    self->unk_68 = 0;
    self->unk_90 = 0;
    self->unk_94 = 0;
    self->unk_98 = arg6;
    self->unk_9C = arg4;
    self->unk_A0 = 1.0f;
    self->unk_A4 = 1.0f / func_0016B6B0(12.0f, 16.0f);
    self->unk_A8 = arg3;
    self->unk_AC = 0.03125f;
    self->unk_B0 = 0;
    self->unk_E0 = 0.0f;
    self->unk_E4 = 0.0f;
    self->unk_E8 = 0.0f;
    self->unk_D0 = 0.0f;
    /* 1.5707964f is pi / 2 */
    self->unk_D4 = 1.5707964f;
    self->unk_D8 = 1.0f;
    self->unk_DC = 1.0f;
    self->unk_F0.unk_0.vec0.x = 0.0f;
    self->unk_F0.unk_0.vec0.y = 0.0f;
    self->unk_F0.unk_0.vec0.z = 0.0f;
    self->unk_F0.unk_0.vec0.w = 1.0f;
    self->unk_F0.unk_10.vec0.x = arg3;
    self->unk_F0.unk_10.vec0.y = arg3 * arg3;

    p = __nw__FUi(sizeof(Obj_00167D4C));
    if (p != 0) {
        p->unk_0 = &D_0069C300;
        p->unk_0 = &D_0069C480;
        p->unk_30 = &self->unk_F0;
        p->unk_4 = 0;
        p->unk_10 = *p->unk_30;
    }
    self->unk_114 = p;

    q = __nw__FUi(sizeof(Obj_00167DA0));
    if (q != 0) {
        q->unk_0 = &D_0069C330;
        q->unk_0 = &D_0069C4E0;
        q->unk_4 = 1;
        q->unk_8 = &self->unk_114;
    }
    self->unk_110 = q;
    self->unk_118 = 3;
    self->unk_11C = 2;
    self->unk_120 = 1.0f;
    return self;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_001666F0", func_00167E20);
