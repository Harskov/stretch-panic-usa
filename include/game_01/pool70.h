#ifndef GAME_01_POOL70_H
#define GAME_01_POOL70_H
#include "common.h"

/* The 8-entry, 0x40-byte slot array embedded at +0x70 of its owner, agreed by
   func_00157650, func_001578C0, func_001580D0 and func_00157E60: the in-use byte at
   +0x0 of a slot (tested by func_00157650 and func_00157E60, cleared by func_001578C0
   and func_001580D0), and the interleaved position/velocity floats at +0x20..+0x37
   (integrated by func_001578C0 and func_001580D0). func_00157920 and func_00158130 draw one
   slot: they add the slot's vector at +0x10 to the owner's at +0x10, and multiply the slot's
   floats at +0x20 and +0x30 by the owner's at +0x54 and +0x58. func_001575E0 and
   func_00157DF0 test the owner's byte at +0x50 before walking the slots. */
typedef struct Slot40 {
    /* 0x00 */ unsigned char unk_0;
    unsigned char unk_01[0xF];
    /* 0x10 */ Vec unk_10;
    /* 0x20 */ float unk_20;
    /* 0x24 */ float unk_24;
    /* 0x28 */ float unk_28;
    /* 0x2C */ float unk_2C;
    /* 0x30 */ float unk_30;
    /* 0x34 */ float unk_34;
    unsigned char unk_38[8];
} Slot40;

typedef struct Obj270 {
    unsigned char unk_00[0x10];
    /* 0x10 */ Vec unk_10;
    unsigned char unk_20[0x30];
    /* 0x50 */ unsigned char unk_50;
    unsigned char unk_51[3];
    /* 0x54 */ float unk_54;
    /* 0x58 */ float unk_58;
    unsigned char unk_5C[0x14];
    /* 0x70 */ Slot40 unk_70[8];
} Obj270;
#endif
