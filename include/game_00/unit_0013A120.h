#ifndef GAME_00_UNIT_0013A120_H
#define GAME_00_UNIT_0013A120_H
#include "common.h"
#include "game_00/unit_00134FD0.h"

/* The classes unit_0013A120 derives from Obj_00135570, with the constructors unit_0013B1F0 calls. */

typedef struct Obj_0013A880 {
    /* 0x00 */ Obj_00135570 unk_0;
    u8 pad_24[0xC];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} Obj_0013A880;

typedef struct Obj_0013AC50 {
    /* 0x00 */ Obj_00135570 unk_0;
    /* 0x24 */ struct Elem_0013AC90 *unk_24;
} Obj_0013AC50;

#ifdef __cplusplus
extern "C" {
#endif

Obj_0013A880 *func_0013A880(Obj_0013A880 *self, Obj_00135570 **head_a, Obj_00135570 **head_b);
Obj_0013AC50 *func_0013AC50(Obj_0013AC50 *self, Obj_00135570 **head_a, Obj_00135570 **head_b);

#ifdef __cplusplus
}
#endif

#endif
