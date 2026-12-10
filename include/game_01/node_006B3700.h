#ifndef GAME_01_NODE_006B3700_H
#define GAME_01_NODE_006B3700_H
#include "common.h"

/* An element of the lists whose heads D_006B3700 holds, for the C++ units. */
class Obj_0016C690 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
};

class Node : public Obj_0016C690 {
public:
    unsigned char unk_04[0x38];
    Node *unk_3C;
};

extern Node *D_006B3700[];
#endif
