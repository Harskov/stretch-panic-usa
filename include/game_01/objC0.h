#ifndef GAME_01_OBJC0_H
#define GAME_01_OBJC0_H
#include "types.h"
/* The object whose word at +0xC0 is switched on by func_00168360 and func_001683A0,
   which take it as their second parameter; func_00168470 calls through the vtable of the object
   at +0x00. */
typedef struct ObjC0 {
    struct Sub_00168470 *unk_00;
    u8 unk_04[0xBC];
    s32 unk_C0;
} ObjC0;
#endif
