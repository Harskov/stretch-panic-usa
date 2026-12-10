#include "common.h"
#include "game_01/rec10.h"
#include "game_01/obj530.h"
#include "vec.h"
#include "game_00/unit_0012DF10.h"
#include "game_01/obj_006A6B80.h"

extern "C" {

typedef struct Node {
    unsigned char unk_00[0x60];
    u32 unk_60;
    unsigned char unk_64[0x10];
    /* 0x74 */ struct Node *next;
} Node;

extern s32 *D_006A6D10;

extern s32 func_0013DF50(s32, s32, s32, s32, s32, s32);

extern Node *D_006A6C38;

extern s32 D_0069CDD0;

extern s32 D_006AF4E8;

void func_001319D0(...);

void func_00173070(...);

void __dl__FPv(void *);

extern "C" bool func_0016BEB0(s32 *arg0);

Rec10 *func_0016BDF0(Rec10 *arg0) {
    arg0->unk_00 = 0;
    arg0->unk_04 = 0;
    arg0->unk_08 = 0;
    arg0->unk_0C = 0;
    return arg0;
}

class Sub_0016C040 {
public:
    virtual void unk_8();
    virtual void unk_C();
    virtual void unk_10();
    virtual void unk_14();
    virtual void unk_18();
    virtual s32 unk_1C(Quad *, Quad *, Quad *);
};

typedef struct Obj_0016C040 {
    /* 0x00 */ Sub_0016C040 *unk_0;
    u8 unk_4[0xCC];
} Obj_0016C040;

extern "C" s32 func_0016C040(Quad *arg0, Vec *arg1);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016BDF0", func_0016BE10);

void func_0016BE80(Rec10 *arg0, s32 arg1) {
    arg0->unk_00 = 1;
    arg0->unk_04 = 0;
    arg0->unk_08 = arg1;
    arg0->unk_0C = 0;
}

u8 func_0016BEA0(Rec10 *arg0) {
    return arg0->unk_0C;
}

/* true when the word at the pointer is zero */
bool func_0016BEB0(s32 *arg0)
{
    bool r;

    r = true;
    if (*arg0 != 0)
        r = false;
    return r;
}

void func_0016BED0(s32 mode, u32 flags, Holder *o, s32 idx, f32 v)
{
    s32 sel;
    u8 big;
    s32 code;
    f32 f;

    if (v > 0.9f) {
        big = 1;
    } else {
        big = 0;
    }
    if (mode == 0) {
        if (flags & 0x20000) {
            f = 0.85f;
            sel = 0;
            code = big ? 0xD : 0xE;
        } else if (flags & 0x8000000) {
            f = 1.0f;
            sel = 0;
            code = big ? 0xF : 0x10;
        } else {
            f = 1.0f;
            sel = 0;
            code = big ? 0xB : 0xC;
        }
    } else {
        switch (mode) {
        case 1:
        case 2:
        case 4:
            f = 1.0f;
            code = 0x15;
            sel = 0;
            break;
        case 3:
            f = 1.0f;
            code = 0x16;
            sel = 0;
            break;
        }
    }
    o->unk_60[idx].unk_18 = f;
    o->unk_60[idx].unk_00 = func_0013DF50(o->unk_60[idx].unk_00, D_006A6D10[sel], code,
                                          o->unk_60[idx].unk_04, o->unk_60[idx].unk_0C,
                                          o->unk_60[idx].unk_08);
}

/* Steps a copy of arg0 by the vector the manager gives, up to 20 times, until the
   record's object reports a hit; then hands the scaled step to func_0012E9A0. */
s32 func_0016C040(Quad *arg0, Vec *arg1)
{
    Obj_0016C040 rec;
    Quad cur;
    Quad step;
    Quad out;
    s32 i;
    f32 num;

    D_006A6B80->m4(&rec);
    cur = *arg0;
    step = *D_006A6B80->m12(&cur.vec0);
    i = 20;
    do {
        if (rec.unk_0->unk_1C(&cur, &step, &out)) {
            num = -func_0012E970(&out.vec0, &cur.vec0);
            func_0012E9A0(&cur.vec0, &step.vec0, arg1, num / func_0012E950(&out.vec0, &step.vec0));
            return 1;
        }
        inline_0015A4A0(&cur.vec0, &step.vec0);
    } while (--i > 0);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016BDF0", func_0016C150);

void func_0016C260(void) {
    Node *p;

    for (p = D_006A6C38; p != 0; p = p->next) {
        p->unk_60 |= 0x10000;
    }
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016BDF0", func_0016C2A0);

/* destructor-shaped: restores the vtable, runs the base teardown, and deletes the object when the flag is positive */
s32 **func_0016C340(s32 **arg0, s16 arg1)
{
    if (arg0 != 0) {
        *arg0 = &D_0069CDD0;
        func_00173070();
        D_006AF4E8 = 0;
        func_001319D0(arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016BDF0", func_0016C3B0);

INCLUDE_ASM("asm/nonmatchings/game_01/unit_0016BDF0", func_0016C480);

}
