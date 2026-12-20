#ifndef GAME_00_UNIT_001227B0_H
#define GAME_00_UNIT_001227B0_H
#include "common.h"

/* The base class that holds a DMA channel and the two buffers sent on it in turn, with
   the functions that append one quadword to the current buffer. */

typedef struct Sub_00123370 {
    /* 0x00 */ u32 pad_0 : 6;
    /* 0x00 */ u32 unk_0 : 1;
} Sub_00123370;

typedef struct Elem_00123370 {
    /* 0x00 */ u64 *unk_0;
    /* 0x04 */ u64 *cursor;
} Elem_00123370;

typedef struct Obj_00123370 {
    /* 0x00 */ Sub_00123370 *unk_0;
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ Elem_00123370 *unk_8;
    /* 0x0C */ Elem_00123370 unk_C[2];
} Obj_00123370;

#ifdef __cplusplus
extern "C" {
#endif

Obj_00123370 *func_00123370(Obj_00123370 *o);
void func_00123400(Obj_00123370 *o, s32 arg1, u32 arg2, void *arg3);
void func_00123480(Obj_00123370 *o, s32 arg1, s64 arg2, u32 arg3, void *arg4);
void func_001234E0(Obj_00123370 *o, u32 arg1);

#ifdef __cplusplus
}
#endif

#endif
