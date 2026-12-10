#include "common.h"

class Obj_0016C720 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4(int);
};

class Elem_0016C720 : public Obj_0016C720 {
public:
    unsigned char unk_04[0x44];
    Elem_0016C720 *unk_48;
};

extern Elem_0016C720 *D_006B3880;

extern "C" int func_0016C720(int arg0, int arg1);

int func_0016C720(int arg0, int arg1)
{
    Elem_0016C720 *p;

    for (p = D_006B3880; p != 0; p = p->unk_48) {
        p->m4(arg1);
    }
    return 0;
}
