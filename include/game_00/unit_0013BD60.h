#ifndef GAME_00_UNIT_0013BD60_H
#define GAME_00_UNIT_0013BD60_H
#include "common.h"

/* The object func_0013BD60 allocates and publishes in D_006A6D18. */
typedef struct Obj_006A6D18 {
    /* 0x00 */ u8 pad_0[0x60];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
} Obj_006A6D18;

typedef struct Elem_0013C1C0 {
    /* 0x00 */ s32 unk_0;
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ s32 unk_8;
    /* 0x0C */ s32 unk_C;
    u8 pad_10[0x10];
} Elem_0013C1C0;

/* One object of the list that starts at D_006A6D08: func_0013C1C0 walks the list, and
   func_0013BC80 takes an object out of it. */
typedef struct Obj_0013BC80 {
    /* 0x00 */ s32 *unk_0;
    u8 pad_4[0x5C];
    /* 0x60 */ Elem_0013C1C0 *unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ struct Obj_0013BC80 *link_68;
    /* 0x6C */ struct Obj_0013BC80 *link_6C;
} Obj_0013BC80;

#ifdef __cplusplus
extern "C" {
#endif

extern Obj_0013BC80 *D_006A6D08;

extern Obj_006A6D18 *D_006A6D18;

extern s32 D_006A6D20;

/* The array func_0013BD60 allocates, one word for each of the entries it is asked for. */
extern s32 *D_006A6D10;

/* The functions of unit_0013BD60 other units call. */
void func_0013BD60(s32 arg0);
void func_0013C1C0(Obj_006A6D18 *arg0);
void func_0013C2E0(void);
int func_0013C590(s32 arg0, s32 *arg1);
s8 func_0013C7A0(s32 arg0);

#ifdef __cplusplus
}
#endif

#endif
