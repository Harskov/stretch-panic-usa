#ifndef GAME_01_OBJ168_H
#define GAME_01_OBJ168_H
#include "common.h"
#include "game_01/obj530.h"
/* The object holding the counter pair at +0x164/+0x168, agreed by func_0016DC80 and
   func_0016DCD0: func_0016DC80 counts +0x168 down and, when it reaches zero, clears
   bit 0x04000000 of the flag word at +0x60 and zeroes +0x164; func_0016DCD0 copies
   both words from one object of this layout to another. func_0016DC30 passes the
   object and its word at +0x134 to func_0016DC40, which stores that word at +0x164. The flag word at +0x60 is the
   offset Obj1F0 (include/game_01/obj1F0.h) also carries a flag word at, but no
   function reaches both layouts, so they are kept apart. */
typedef struct Obj168 {
    unsigned char unk_00[0x10];
    /* 0x10 */ Quad unk_10;
    unsigned char unk_20[0x40];
    /* 0x60 */ u32 unk_60;
    unsigned char unk_64[0xA8];
    /* 0x10C */ Holder *unk_10C;
    /* 0x110 */ s32 unk_110;
    unsigned char unk_114[0x20];
    /* 0x134 */ s32 unk_134;
    /* 0x138 */ f32 unk_138;
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ Quad unk_140;
    /* 0x150 */ Quad unk_150;
    unsigned char unk_160[0x4];
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ s32 unk_16C;
    /* 0x170 */ s32 unk_170;
} Obj168;

void func_0016DC40(Obj168 *arg0, s32 arg1);
#endif
