#ifndef GAME_00_OBJ_006A6700_H
#define GAME_00_OBJ_006A6700_H
#include "common.h"

/* The three words func_00121C10 fills at D_006A6700 and returns the address of. */
typedef struct Obj_006A6700 {
    /* 0x00 */ s32 unk_0;
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ f32 unk_8;
} Obj_006A6700;

#ifdef __cplusplus
extern "C" {
#endif

Obj_006A6700 *func_00121C10(s32 arg0);

#ifdef __cplusplus
}
#endif
#endif
