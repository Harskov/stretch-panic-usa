#include "common.h"
#include "game_memcard/unit_00145A90.h"
#include "game_memcard/unit_00146FD0.h"
#include "game_memcard/unit_00147EE0.h"

extern s32 D_006AEE70;

extern s32 D_006AEEA0;

extern s32 D_006AEEF0;

extern s32 D_006AEEF8;

extern s32 D_006AEF00;

extern s32 D_006AEF10;

extern s32 D_006AEF18;

extern s32 D_006AEF20;

extern s32 D_006AEF28;

extern s32 D_006AEF38;

extern s32 D_006AEF40;

extern s32 D_006AEF48;

extern s32 D_006AEF50;

extern s32 D_006AEF58;

extern s32 D_006AEF78;

extern s32 D_006AEF80;

extern s32 D_006AEF88;

extern s32 D_006AEFD0;

s32 sceMcInit(void);

void func_00147BE0(void);

extern s32 D_006AEE68;

extern s32 D_006AEED8;

extern s32 D_006AEE80;

extern s32 D_006AEE88;

extern s32 D_006AEE90;

extern s32 D_006AEEC8;

extern s32 D_006AEED0;

extern s32 D_006AEE78;

s32 func_00146230(s32 arg0, s32 arg1, s32 arg2);

s32 func_001463A0(void);

s32 func_001463B0(void);

void func_00146C60(void);

void func_00146D00(void);

void func_00146D80(void);

void func_00146E90(void);

extern char D_0069BDE0[];

extern s32 D_006AF080;

extern s32 D_006AF088;

s32 func_00147C90(char *, s32);

s32 func_00147D50(void);

s32 func_00147D60(s32, void *, s32);

s32 func_00147D90(s32);

void func_00145A90(s32 arg0)
{
    D_006AEE70 = arg0;
    D_006AEE68 = 0;
    D_006AEED8 = 0xE;
}

s32 func_00145AB0(void)
{
    func_00147B80(0);
    return 0;
}

s32 func_00145AD0(void)
{
    func_00147B80(1);
    if (func_001463A0() == 1)
        return 0;
    switch (func_001463B0()) {
    case 0:
        D_006AEE78 = 11;
        break;
    case 1:
    case 3:
        D_006AEE78 = 13;
        break;
    case 2:
        D_006AEE78 = 7;
        break;
    }
    return -3;
}

s32 func_00145B80(void)
{
    return func_00147B80(2);
}

s32 func_00145B90(void)
{
    s32 ret;

    func_00147B80(3);
    ret = func_00146230(D_006AEE80, D_006AEE88, D_006AEE90);
    switch (ret) {
    case 0:
        return 0;
    case -1:
    case -2:
        return -1;
    default:
        D_006AEE78 = ret;
        return -3;
    }
}

s32 func_00145C20(void)
{
    return func_00147B80(4);
}

s32 func_00145C30(void)
{
    s32 arg;

    switch (D_006AEE78) {
    case 11:
        arg = 5;
        break;
    case 13:
        arg = 6;
        break;
    case 9:
        arg = 7;
        break;
    case 7:
        arg = 8;
        break;
    default:
        arg = 9;
        break;
    }
    return func_00147B80(arg);
}

s32 func_00145C90(s32 arg0, s32 arg1, s32 arg2)
{
    D_006AEE80 = arg0;
    D_006AEE88 = arg1;
    D_006AEE90 = arg2;
    D_006AEE70 = 0;
    D_006AEEC8 = 1;
    D_006AEED0 = -1;
    D_006AEED8 = 0xE;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game_memcard/unit_00145A90", func_00145CE0);

/* Memory-card start-up: initialises the libmc client, then clears the card state
   words (D_006AEF40 alone starts at 1) around a call to func_00147BE0. */
void func_00145F00(void)
{
    sceMcInit();
    D_006AEEF0 = 0;
    D_006AEEF8 = 0;
    D_006AEF10 = 0;
    D_006AEF18 = 0;
    D_006AEF20 = 0;
    D_006AEF28 = 0;
    D_006AEF38 = 0;
    D_006AEF48 = 0;
    D_006AEF50 = 0;
    D_006AEF58 = 0;
    D_006AEF78 = 0;
    D_006AEF88 = 0;
    D_006AEFD0 = 0;
    D_006AEE70 = 0;
    D_006AEEA0 = 0;
    D_006AEF40 = 1;
    func_00147BE0();
    D_006AEF00 = 0;
    D_006AEF80 = 0;
}

/* Calls the handler for the memory-card state in D_006AEEF8, then adds one to the call
   count in D_006AEEF0. */
void func_00145FC0(void)
{
    switch (D_006AEEF8) {
    case 0:
        func_00146C60();
        break;
    case 1:
        func_00146D80();
        break;
    case 2:
        func_00146D00();
        break;
    case 3:
        func_00146E90();
        break;
    }
    D_006AEEF0++;
}

/* Steps a five-stage sequence kept in D_006AEF88, one call per stage; a call returning 0
   advances the stage. Returns -1 while the sequence is still running, otherwise a code
   (probably the failing stage, or 0 at the end) and resets the stage words. */
s32 func_00146060(const char *arg0, const void *arg1, s32 arg2)
{
    s32 result;
    s32 v;

    result = -1;
    switch (D_006AEF88) {
    case 0:
        D_006AEF00 = 1;
        switch (func_00147DC0(arg0, arg2)) {
        case 0:
            D_006AEF88 = 1;
            break;
        case 8:
            result = 8;
            break;
        case -3:
            result = -3;
            break;
        }
        break;
    case 1:
        switch (func_00147F50(D_0069BDE0)) {
        case 0:
            D_006AEF88 = 2;
            break;
        case -3:
            result = 2;
            break;
        }
        break;
    case 2:
        v = func_00147EE0();
        D_006AF080 = v;
        switch (v) {
        case 0:
            D_006AEF88 = 3;
            break;
        case -3:
            result = 3;
            break;
        }
        break;
    case 3:
        switch (func_00147EF0(D_006AF080, arg1, arg2)) {
        case 0:
            D_006AEF88 = 4;
            break;
        case -3:
            result = 5;
            break;
        }
        break;
    case 4:
        switch (func_00147F20(D_006AF080)) {
        case 0:
            result = 0;
            break;
        case -3:
            result = 6;
            break;
        }
        break;
    }
    if (result != -1) {
        D_006AEF88 = 0;
        D_006AEF00 = 0;
    }
    return result;
}

// Runs one stage of a four-stage operation per call; D_006AEFD0 holds the stage.
// Returns -1 while the operation is still running. Otherwise it returns the outcome
// and sets the stage back to 0.
s32 func_00146230(s32 arg0, s32 arg1, s32 arg2)
{
    s32 result;
    s32 r;

    result = -1;
    switch (D_006AEFD0) {
    case 0:
        D_006AEF00 = 1;
        r = func_00147C90((char *)arg0, arg2);
        switch (r) {
        case 0:
            D_006AEFD0 = 1;
            break;
        case -1:
            break;
        default:
            result = r;
            break;
        }
        break;
    case 1:
        r = func_00147D50();
        D_006AF088 = r;
        switch (r) {
        case 0:
            D_006AEFD0 = 2;
            break;
        case -3:
            result = 3;
            break;
        }
        break;
    case 2:
        r = func_00147D60(D_006AF088, (void *)arg1, arg2);
        switch (r) {
        case 0:
            D_006AEFD0 = 3;
            break;
        case -3:
            result = 4;
            break;
        }
        break;
    case 3:
        r = func_00147D90(D_006AF088);
        switch (r) {
        case 0:
            result = 0;
            break;
        case -3:
            result = 6;
            break;
        }
        break;
    }
    if (result != -1) {
        D_006AEFD0 = 0;
        D_006AEF00 = 0;
    }
    return result;
}

s32 func_001463A0(void)
{
    return D_006AEF38;
}

s32 func_001463B0(void)
{
    return D_006AEF48;
}

s32 func_001463C0(void)
{
    return D_006AEF50;
}

s32 func_001463D0(void)
{
    return D_006AEF80;
}

s32 func_001463E0(void)
{
    return D_006AEF40;
}
