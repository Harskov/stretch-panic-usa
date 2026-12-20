#ifndef GAME_00_UNIT_0013B1F0_H
#define GAME_00_UNIT_0013B1F0_H
#include "common.h"
#include "game_00/unit_00134FD0.h"
#include "game_00/unit_00136A60.h"
#include "game_00/unit_0013A120.h"

/* The object func_0013B350 builds and publishes in D_006A6D00. Every part stands in the list
   headed at +0x100 and in one of the twelve lists headed from +0x104 on. */
typedef struct Obj_0013B350 {
    /* 0x00 */ s32 *unk_0;
    u8 pad_4[0x60];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    u8 pad_6C[0x24];
    /* 0x90 */ Obj_00139ED0 *unk_90;
    /* 0x94 */ Obj_00135770 *unk_94;
    /* 0x98 */ Obj_001368A0 *unk_98;
    /* 0x9C */ Obj_00136440 *unk_9C;
    /* 0xA0 */ Obj_0013A880 *unk_A0;
    /* 0xA4 */ Obj_0013AC50 *unk_A4;
    u8 pad_A8[0x8];
    /* 0xB0 */ Vec unk_B0;
    /* 0xC0 */ Vec unk_C0;
    /* 0xD0 */ Vec unk_D0;
    /* 0xE0 */ Vec unk_E0;
    /* 0xF0 */ f32 unk_F0;
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ f32 unk_F8;
    u8 pad_FC[0x4];
    /* 0x100 */ Obj_00135570 *unk_100;
    /* 0x104 */ Obj_00135570 *unk_104[12];
} Obj_0013B350;

#ifdef __cplusplus
extern "C" {
#endif

extern Obj_0013B350 *D_006A6D00;

#ifdef __cplusplus
}
#endif

#endif
