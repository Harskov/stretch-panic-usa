#ifndef OBJ_0012FB30_H
#define OBJ_0012FB30_H

#include "game_00/unit_0012DF10.h"

typedef struct Sub_0012FF90 {
    /* 0x00 */ Vec unk_0;
    u8 pad_10[4];
    /* 0x14 */ f32 unk_14;
} Sub_0012FF90;

typedef struct Elem_0012FB30 {
    /* 0x00 */ Vec unk_0;
    /* 0x10 */ Vec unk_10;
    /* 0x20 */ Vec unk_20;
    /* 0x30 */ Vec unk_30;
} Elem_0012FB30;

typedef struct Sub_0012FB30 {
    /* 0x00 */ s32 count;
    /* 0x04 */ Elem_0012FB30 *unk_4;
} Sub_0012FB30;

#endif
