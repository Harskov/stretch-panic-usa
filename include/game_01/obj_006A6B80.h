#ifndef GAME_01_OBJ_006A6B80_H
#define GAME_01_OBJ_006A6B80_H
#include "common.h"

/* The object D_006A6B80 points to, for the C++ units. Its virtual members at +0x34 and +0x38 of
   the vtable take a point and return a vector's address; the one at +0x18 fills a record its
   caller keeps on the stack (func_0016C040). */
class Obj_006A6B80 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4(void *);
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual Quad *m11(Vec *);
    virtual Quad *m12(Vec *);
};

extern Obj_006A6B80 *D_006A6B80;
#endif
