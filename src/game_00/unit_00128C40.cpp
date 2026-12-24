#include "common.h"

extern "C" {

extern s32 D_001A0970[];

extern s32 D_006A6980;

extern s32 D_006A6990;

extern s32 D_006A6998;

s32 mwLoadOverlay(s32, s32);

extern s32 D_0069C290;

void __dl__FPv(void *);

extern u8 D_006A6A00[];

typedef struct Obj_0012A8C0 {
    /* 0x00 */ s32 unk_0;
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ s32 unk_8;
} Obj_0012A8C0;

Obj_0012A8C0 *func_0012A8C0(Obj_0012A8C0 *o);

extern u8 D_001A0850[];

extern u8 D_001A0851[];

s32 rand(...);

extern s32 D_006A66F8;

s32 func_001215E0(s32, s32);

void func_001208A0(s32, s32, s32);

class Elem_00129240 {
public:
    virtual void unk_8();
    virtual void unk_C();
    virtual void unk_10();
    virtual void unk_14();

    /* 0x04 */ u8 pad_4[0x7C];
    /* 0x80 */ void *unk_80;
    /* 0x84 */ Elem_00129240 *unk_84;
};

class Obj_00129240 {
public:
    virtual void unk_8();
    virtual void unk_C();
    virtual void unk_10();
    virtual void unk_14();
    virtual void unk_18();
    virtual void unk_1C();
    virtual void unk_20(void *arg0);

    /* 0x04 */ Obj_0012A8C0 unk_4;
};

extern "C" void func_0012A910(Obj_0012A8C0 *o);

extern "C" void func_00129240(Obj_00129240 *arg0, Elem_00129240 *arg1);

// loads overlay D_006A6990 (an index into the table at D_001A0970) only when it is not the one D_006A6998
// records as loaded; a failed load is repeated until it succeeds
void func_00128C40(void)
{
    if (D_006A6990 ^ D_006A6998) {
        D_006A6998 = D_006A6990;
        while (mwLoadOverlay(D_001A0970[D_006A6990], D_006A6980) == 0) {
        }
    }
}

class Obj_00129010 {
public:
    virtual ~Obj_00129010();
};

extern Obj_00129010 *D_006A6988;

extern "C" void func_00129010(void);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00128C40", func_00128CB0);

void func_00129010(void)
{
    delete D_006A6988;
}

/* Selects the overlay func_00128C40 loads next. */
void func_00129050(s32 arg0)
{
    D_006A6990 = arg0;
}

/* Returns the overlay index D_006A6990 (func_00128C40 loads that overlay). */
s32 func_00129060(void)
{
    return D_006A6990;
}

void func_00129070(s32 arg0)
{
    D_001A0850[arg0 * 4] = (rand() >> 3) % 9;
    D_001A0851[arg0 * 4] = (rand() >> 3) % 3;
}

s32 **func_001290E0(s32 **arg0)
{
    s32 i;
    u8 *p;

    *arg0 = &D_0069C290;
    func_0012A8C0((Obj_0012A8C0 *)(arg0 + 1));
    p = D_006A6A00;
    for (i = 0; i < 8; i++) {
        *p = 0;
        p++;
    }
    return arg0;
}

s32 **func_00129140(s32 **arg0, s16 arg1)
{
    if (arg0 != 0) {
        *arg0 = &D_0069C290;
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00128C40", func_00129190);

// calls each list element's slot at +0x14 and hands its non-null +0x80 pointer to arg0's slot at +0x20,
// then calls func_0012A910 on arg0's member at +0x4
void func_00129240(Obj_00129240 *arg0, Elem_00129240 *arg1)
{
    Elem_00129240 *next;

    while (arg1 != 0) {
        next = arg1->unk_84;
        arg1->unk_14();
        if (arg1->unk_80 != 0) {
            arg0->unk_20(arg1->unk_80);
        }
        arg1 = next;
    }
    func_0012A910(&arg0->unk_4);
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00128C40", func_001292C0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00128C40", func_001296C0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00128C40", func_0012A0B0);

Obj_0012A8C0 *func_0012A8C0(Obj_0012A8C0 *o)
{
    o->unk_0 = 0;
    o->unk_4 = 0;
    o->unk_8 = 0;
    func_001208A0(func_001215E0(D_006A66F8, 0), 0, 0);
    return o;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00128C40", func_0012A910);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00128C40", func_0012AA10);

}
