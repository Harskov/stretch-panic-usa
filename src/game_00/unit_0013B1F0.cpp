#include "common.h"
#include "game_00/unit_0013B1F0.h"

extern "C" {

typedef struct Obj0013BD20 {
    u8 pad0[0x10];
    /* 0x10 */ Vec unk_10;
    /* 0x20 */ Vec unk_20;
    /* 0x30 */ Vec unk_30[3];
} Obj0013BD20;

void *__nw__FUi(u32 size);

void func_00138F80(void *obj, Obj_00135570 **head_a, Obj_00135570 **head_b, f32 x, f32 y);

typedef struct Obj_0013BC80 {
    /* 0x00 */ s32 *unk_0;
    u8 pad_4[0x5C];
    /* 0x60 */ void *unk_60;
    u8 pad_64[0x4];
    /* 0x68 */ struct Obj_0013BC80 *link_68;
    /* 0x6C */ struct Obj_0013BC80 *link_6C;
} Obj_0013BC80;

extern s32 D_0069C718;

extern s32 D_006A6D08;

void __dla__FPv(void *p);

void __dl__FPv(void *p);

extern s32 D_0069C580;

void func_001318C0(void *obj, s32 a, s32 b);

class Sub_0013B720 {
public:
    virtual ~Sub_0013B720();
    virtual int m1();
    u8 pad_4[8];
    /* 0x0C */ Sub_0013B720 *unk_C;
};

struct Obj_0013B720 {
    u8 pad_0[0x100];
    /* 0x100 */ Sub_0013B720 *unk_100;
};

extern "C" s32 func_0013B720(Obj_0013B720 *arg0);

class Obj_0013B1F0 {
public:
    virtual ~Obj_0013B1F0();
};

extern "C" void func_0013B1F0(Obj_0013B1F0 *arg0);

/* Destroys the object through its virtual destructor and frees it; a null pointer is skipped. */
void func_0013B1F0(Obj_0013B1F0 *arg0)
{
    delete arg0;
}

void *func_0013B220(void)
{
    void *obj;

    if ((obj = __nw__FUi(0x50)) != 0) {
        func_00138F80(obj, &D_006A6D00->unk_100, &D_006A6D00->unk_104[7], 240.0f, -136.0f);
    }
    return obj;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0013B1F0", func_0013B280);

Obj_00139740 *func_0013B2B0(s32 arg0)
{
    Obj_00139740 *obj;

    if ((obj = (Obj_00139740 *)__nw__FUi(sizeof(Obj_00139740))) != 0) {
        func_00139740(obj, arg0, &D_006A6D00->unk_100, &D_006A6D00->unk_104[8], 0.0f, -176.0f);
    }
    return obj;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0013B1F0", func_0013B320);

/* Sets up the object, publishes it in D_006A6D00, then builds its six parts, each handed
   the word at +0x100 and one slot of the table after it. */
Obj_0013B350 *func_0013B350(Obj_0013B350 *arg0)
{
    // !FAKE: the object pointer is kept in a stack slot and reread after every store through it; only a volatile local reproduces that, and the plain copy self stands for the single reread the bytes share between two uses
    Obj_0013B350 * volatile o = arg0;
    Obj_0013B350 *self;
    void *obj;
    s32 i;

    func_001318C0(o, 0x24, 0);
    o->unk_0 = &D_0069C580;
    self = o;
    D_006A6D00 = self;
    self->unk_64 = 0;
    o->unk_68 = 0;
    o->unk_B0.x = 0.0f;
    o->unk_B0.y = 0.0f;
    o->unk_B0.z = 0.0f;
    o->unk_B0.w = 0.0f;
    o->unk_C0.x = 0.75f;
    o->unk_C0.y = 0.75f;
    o->unk_C0.z = 0.75f;
    o->unk_C0.w = 0.5f;
    o->unk_D0.x = 1.0f;
    o->unk_D0.y = 1.0f;
    o->unk_D0.z = 1.0f;
    o->unk_D0.w = 0.5f;
    o->unk_E0.x = 0.0f;
    o->unk_E0.y = 0.0f;
    o->unk_E0.z = 0.0f;
    o->unk_E0.w = 0.0f;
    o->unk_F0 = 1.0f;
    o->unk_F4 = 0.0f;
    o->unk_F8 = 0.0f;
    o->unk_100 = 0;
    for (i = 0; i < 12; i++) {
        o->unk_104[i] = 0;
    }

    if ((obj = __nw__FUi(sizeof(Obj_00139ED0))) != 0) {
        self = o;
        func_00139ED0((Obj_00139ED0 *)obj, &self->unk_100, &self->unk_104[4]);
    }
    o->unk_90 = (Obj_00139ED0 *)obj;
    if ((obj = __nw__FUi(sizeof(Obj_00135770))) != 0) {
        self = o;
        func_001356A0((Obj_00135770 *)obj, &self->unk_100, &self->unk_104[0]);
    }
    o->unk_94 = (Obj_00135770 *)obj;
    if ((obj = __nw__FUi(sizeof(Obj_001368A0))) != 0) {
        self = o;
        func_001368A0((Obj_001368A0 *)obj, &self->unk_100, &self->unk_104[3]);
    }
    o->unk_98 = (Obj_001368A0 *)obj;
    if ((obj = __nw__FUi(sizeof(Obj_00136440))) != 0) {
        self = o;
        func_00136440((Obj_00136440 *)obj, &self->unk_100, &self->unk_104[9]);
    }
    o->unk_9C = (Obj_00136440 *)obj;
    if ((obj = __nw__FUi(sizeof(Obj_0013A880))) != 0) {
        self = o;
        func_0013A880((Obj_0013A880 *)obj, &self->unk_100, &self->unk_104[10]);
    }
    o->unk_A0 = (Obj_0013A880 *)obj;
    if ((obj = __nw__FUi(sizeof(Obj_0013AC50))) != 0) {
        self = o;
        func_0013AC50((Obj_0013AC50 *)obj, &self->unk_100, &self->unk_104[11]);
    }
    o->unk_A4 = (Obj_0013AC50 *)obj;
    return o;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0013B1F0", func_0013B590);

s32 func_0013B720(Obj_0013B720 *arg0) {
    Sub_0013B720 *cur = arg0->unk_100;
    Sub_0013B720 *next;

    if (cur != 0) {
        do {
            next = cur->unk_C;
            if (cur->m1() == 0) {
                delete cur;
            }
            cur = next;
        } while (next != 0);
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0013B1F0", func_0013B7A0);

void func_0013BAE0(void) {
}

void func_0013BAF0(void) {
}

int func_0013BB00(void) {
    return 0;
}

void func_0013BB10(void) {
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0013B1F0", func_0013BB20);

/* Probably a destructor in the compiler's shape: the word at +0x0 is reset, the array at
   +0x60 freed with delete[], the object unlinked from a two-way list whose head is
   D_006A6D08, and the storage freed when the flag argument is positive. */
Obj_0013BC80 *func_0013BC80(Obj_0013BC80 *o, s16 arg1)
{
    if (o != 0) {
        o->unk_0 = &D_0069C718;
        __dla__FPv(o->unk_60);
        if (o->link_6C != 0)
            o->link_6C->link_68 = o->link_68;
        if (o->link_68 != 0)
            o->link_68->link_6C = o->link_6C;
        else
            D_006A6D08 = (s32)o->link_6C;
        if (arg1 > 0)
            __dl__FPv(o);
    }
    return o;
}

void func_0013BD20(Obj0013BD20 *o, register Vec *m)
{
    register Vec *p;

    p = &o->unk_10;
    asm {
        lqc2 vf1, 0x30(m)
        lqc2 vf2, 0(p)
        vsub.xyz vf2, vf1, vf2
        lqc2 vf3, 0(m)
        lqc2 vf4, 0x10(m)
        lqc2 vf5, 0x20(m)
        sqc2 vf1, 0(p)
        sqc2 vf2, 0x10(p)
        sqc2 vf3, 0x20(p)
        sqc2 vf4, 0x30(p)
        sqc2 vf5, 0x40(p)
    }
}

}
