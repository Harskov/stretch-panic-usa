#include "common.h"
#include "obj_006A6730.h"

typedef struct Obj_0013E690 {
    /* 0x000 */ u8 unk_0[0x1AC];
    /* 0x1AC */ s32 unk_1AC;
} Obj_0013E690;

typedef struct Obj_0013E350 {
    /* 0x00 */ s32 *unk_0;
} Obj_0013E350;

extern s32 D_0069C780;

void func_0013E6A0();

void func_001319D0();

void func_0013FB70();

void func_001401F0();

void func_00140D70();

void func_00140F10();

void __dl__FPv(void *);

typedef struct Obj_0013E530 {
    /* 0x000 */ u8 pad_0[0x90];
    /* 0x090 */ Elem_006A6730 unk_90;
    /* 0x0E0 */ u8 pad_E0[0x50];
    /* 0x130 */ s32 unk_130;
} Obj_0013E530;

void func_0013E6C0(Obj_0013E530 *o);

void func_001404D0(Obj_0013E530 *o);

void func_0013FD20(Obj_0013E530 *o);

void func_00141000(Obj_0013E530 *o);

typedef struct Obj_0013E630 {
    /* 0x000 */ u8 pad_0[0x230];
    /* 0x230 */ Elem_006A6730 unk_230;
} Obj_0013E630;

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0013E1D0", func_0013E1D0);

// probably a destructor written out by hand: the table word is reset, the parts are torn
// down, and operator delete runs when the second argument is positive
Obj_0013E350 *func_0013E350(Obj_0013E350 *o, s16 arg1)
{
    if (o != 0) {
        o->unk_0 = &D_0069C780;
        func_0013E6A0();
        func_001401F0(o);
        func_00140F10(o);
        func_0013FB70(o);
        func_00140D70(o);
        func_001319D0(o, 0);
        if (arg1 > 0)
            __dl__FPv(o);
    }
    return o;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0013E1D0", func_0013E3E0);

/* pushes the object's five-quad record onto the current stack of D_006A6730, runs the
   four passes over the object, then pops it again; the bit set in unk_350 is probably
   a dirty flag for that stack */
void func_0013E530(Obj_0013E530 *o)
{
    Obj_006A6730 *g;

    if (o->unk_130 < 4) {
        g = D_006A6730;
        g->cursor[g->unk_378][1] = o->unk_90;
        g->cursor[g->unk_378]++;
        g->unk_350 |= 0x100 << g->unk_378;
        func_0013E6C0(o);
        func_001404D0(o);
        func_0013FD20(o);
        func_00141000(o);
        g = D_006A6730;
        g->cursor[g->unk_378]--;
        g->unk_350 |= 0x100 << g->unk_378;
    }
}

void func_0013E620(void) {
}

/* copies the top block of the selected stack of D_006A6730 into the object when arg1 is 3 */
void func_0013E630(Obj_0013E630 *o, s32 arg1)
{
    if (arg1 == 3) {
        o->unk_230 = *D_006A6730->cursor[D_006A6730->unk_378];
    }
}

void func_0013E690(Obj_0013E690 *o)
{
    o->unk_1AC = 0;
}

void func_0013E6A0(void) {
}

void func_0013E6B0(void) {
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0013E1D0", func_0013E6C0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0013E1D0", func_0013EBD0);

INCLUDE_ASM("asm/nonmatchings/game_00/unit_0013E1D0", func_0013FB70);
