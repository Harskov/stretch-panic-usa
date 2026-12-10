#include "common.h"
#include "game_00/obj_001211E0.h"

extern "C" {

void func_00121250(Obj_001211E0 *o);

typedef struct Sub_001216E0 {
    /* 0x00 */ u8 unk_0[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ s32 flags_24;
    /* 0x28 */ s32 flags;
    /* 0x2C */ s32 flags_2C;
    /* 0x30 */ u8 unk_30[8];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
} Sub_001216E0;

/* An object on the list at unk_18: a vtable at +0x0, the list link at +0xC. */
class Sub_001214F0 {
public:
    virtual void m0();
    virtual void m1();
    /* 0x04 */ u8 unk_4[8];
    /* 0x0C */ Sub_001214F0 *unk_C;
};

typedef struct Obj_001216E0 {
    /* 0x00 */ s32 flags;
    /* 0x04 */ u8 unk_4[0xC];
    /* 0x10 */ s32 count;
    /* 0x14 */ Sub_001216E0 *unk_14;
    /* 0x18 */ Sub_001214F0 *unk_18;
} Obj_001216E0;

extern char gFormat_69B3C0[];

s32 scePadInit(s32 mode);

s32 scePadPortOpen(s32 port, s32 slot, s32 addr);

s32 printf(const char *fmt, ...);

void func_00120A50(Sub_001216E0 *e);

s32 scePadGetState(s32 port, s32 slot);

s32 scePadInfoMode(s32 port, s32 slot, s32 term, s32 offs);

s32 scePadInfoPressMode(s32 port, s32 slot);

s32 scePadRead(s32 port, s32 slot, u8 *rdata);

extern char gFormat_69B380[];

void func_0011FE50(Sub_001216E0 *e);

void func_0011FEA0(Sub_001216E0 *e, u8 *rdata);

typedef struct Obj_001211C0 {
    /* 0x00 */ u8 unk_0[0x28];
    /* 0x28 */ s32 flags;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
} Obj_001211C0;

typedef struct Obj_00120CE0 {
    /* 0x00 */ u8 unk_0[0x22];
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ s32 flags_24;
    /* 0x28 */ s32 flags_28;
    /* 0x2C */ s32 flags_2C;
} Obj_00120CE0;

typedef struct Obj_00121100 {
    /* 0x00 */ u8 unk_0[0x24];
    /* 0x24 */ s32 flags;
    /* 0x28 */ s32 unk_28;
} Obj_00121100;

void func_00120C00(Sub_001216E0 *e);

s32 func_00120E70(Sub_001216E0 *e);

typedef struct Elem_001215E0 {
    /* 0x00 */ u8 unk_0[0x44];
} Elem_001215E0;

typedef struct Obj_001215E0 {
    /* 0x00 */ u8 unk_0[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[8];
    /* 0x1C */ Elem_001215E0 *unk_1C;
    /* 0x20 */ Elem_001215E0 *unk_20;
    /* 0x24 */ Elem_001215E0 *unk_24;
} Obj_001215E0;

void * __nw__FUi(u32);

void *__construct_new_array(void *block, void *ctor, void *dtor, u32 size, s64 n);

void *func_001006F0(s32 size);

void func_00120100(...);

void func_00120160(...);

void func_001201D0(...);

void func_00120270(...);

s32 scePadGetReqState(s32 port, s32 slot);

s32 scePadSetActDirect(s32 port, s32 slot, u8 *data);

s32 scePadSetMainMode(s32 port, s32 slot, s32 offs, s32 lock);

s32 scePadSetActAlign(s32 port, s32 slot, u8 *data);

s32 scePadEnterPressMode(s32 port, s32 slot);

/* Polls one pad: its libpad state, the terminal id of the connected controller
   (0x41, 0x53, 0x73 or 0x79), then the button bytes; a failed scePadRead hangs. */
void func_00120A70(Sub_001216E0 *e)
{
    u8 rdata[32];
    s32 id;
    s32 exid;

    e->unk_1C = scePadGetState(e->unk_14, e->unk_18);
    if (e->unk_1C == 0) {
        e->unk_20 = 0;
    } else if (e->unk_1C == 2) {
        id = scePadInfoMode(e->unk_14, e->unk_18, 1, 0);
        if (id != 0) {
            exid = scePadInfoMode(e->unk_14, e->unk_18, 2, 0);
            if (exid > 0) {
                id = exid;
            }
        }
        if (id == 4) {
            e->unk_20 = 0x41;
        } else if (id == 7) {
            e->unk_20 = 0x53;
        } else {
            e->unk_20 = 0x41;
        }
    } else if (e->unk_1C == 6) {
        if (scePadInfoPressMode(e->unk_14, e->unk_18) == 1) {
            e->unk_20 = 0x79;
        } else {
            e->unk_20 = 0x73;
        }
    }

    if (e->unk_1C == 2 || e->unk_1C == 6) {
        if (scePadRead(e->unk_14, e->unk_18, rdata) == 0) {
            printf(gFormat_69B380);
            while (1) {
            }
        }
        e->unk_22 = (rdata[0] << 8) | rdata[1];
        func_0011FEA0(e, rdata);
    } else {
        e->unk_22 = 0;
        func_0011FE50(e);
    }
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00120A70", func_00120C00);

void func_00120CE0(Obj_00120CE0 *o)
{
    s32 v;

    v = o->flags_28;
    if (v & 1) {
        o->flags_28 = v & ~1;
        o->flags_2C = o->flags_2C | 1;
    }
    if (!(o->flags_2C & 1)) {
        if (o->unk_22 == 0x41) {
            v = o->flags_24;
            if (v & 1) {
                o->flags_24 = v & ~1;
                o->flags_28 = o->flags_28 | 6;
            }
        } else if (o->unk_22 != 0) {
            v = o->flags_24;
            if (!(v & 1)) {
                o->flags_24 = v | 1;
                o->flags_28 = o->flags_28 | 6;
            }
        }
    }
}

void func_00120D90(Obj_001211C0 *o)
{
    if (o->flags & 2) {
        o->flags &= ~2;
        o->unk_2C |= 2;
    }
}

void func_00120DC0(Obj_001211C0 *o)
{
    if (o->flags & 8) {
        o->flags &= ~8;
        o->unk_2C |= 8;
    }
}

void func_00120DF0(Sub_001216E0 *e)
{
    if (e->unk_22 == 0x73) {
        if (e->flags & 4) {
            e->flags &= ~4;
            e->flags_2C |= 4;
        }
    }
}

void func_00120E30(Sub_001216E0 *e)
{
    do {
    } while (func_00120E70(e) == 0);
}

/* One step of the controller's mode setup (main mode, actuator alignment, pressure
   mode): 0 when a step went through and the caller should call again, 1 when it
   should wait; probably the pad library's request states, the caller loops on 0. */
// registers: sp+0x28 = the six bytes passed as scePadSetActAlign's data (actAlign), a2 = scePadSetMainMode's third argument (offs), a3 = its fourth (lock)
s32 func_00120E70(Sub_001216E0 *e)
{
    u8 actAlign[6];
    s32 state;
    s32 offs;
    s32 lock;

    switch (e->unk_38) {
    case 0:
        if (scePadGetReqState(e->unk_14, e->unk_18) != 2) {
            if (e->flags_2C & 1) {
                e->flags_2C &= ~1;
                e->flags |= 2;
                e->flags |= 4;
                e->flags_2C |= 0x10;
                e->unk_38 = 1;
                return 0;
            }
            if (e->flags_2C & 2) {
                e->flags_2C &= ~2;
                e->flags |= 8;
                e->flags_2C |= 0x10;
                e->unk_38 = 3;
                return 0;
            }
            if (e->flags_2C & 4) {
                e->flags_2C &= ~4;
                e->flags |= 8;
                e->flags_2C |= 0x10;
                e->unk_38 = 5;
                return 0;
            }
            if (e->flags_2C & 8) {
                if (scePadSetActDirect(e->unk_14, e->unk_18, e->unk_30) == 1)
                    e->flags_2C &= ~8;
            }
        }
        break;
    case 1:
        offs = (e->flags_24 & 1) ? 1 : 0;
        lock = (e->flags_24 & 2) ? 3 : 2;
        if (scePadSetMainMode(e->unk_14, e->unk_18, offs, lock) == 1) {
            e->unk_38++;
            return 0;
        }
        break;
    case 2:
    case 4:
    case 6:
        state = scePadGetReqState(e->unk_14, e->unk_18);
        if (state == 1) {
            e->unk_38--;
            return 0;
        }
        if (state == 0) {
            e->flags_2C &= ~0x10;
            e->unk_38 = 0;
            return 0;
        }
        break;
    case 3:
        actAlign[0] = 0;
        actAlign[1] = 1;
        actAlign[2] = 0xFF;
        actAlign[3] = 0xFF;
        actAlign[4] = 0xFF;
        actAlign[5] = 0xFF;
        if (scePadSetActAlign(e->unk_14, e->unk_18, actAlign) == 1) {
            e->unk_38++;
            return 0;
        }
        break;
    case 5:
        if (scePadEnterPressMode(e->unk_14, e->unk_18) == 1) {
            e->unk_38++;
            return 0;
        }
        break;
    }
    return 1;
}

/* Sets or clears bit 0 and bit 1 of unk_24 from the two arguments; each actual change sets bit 0 of unk_28
   (probably a changed marker). */
void func_00121100(Obj_00121100 *o, s32 arg1, s32 arg2)
{
    if (arg1 != 0) {
        if (!(o->flags & 1)) {
            o->flags |= 1;
            o->unk_28 |= 1;
        }
    } else {
        if (o->flags & 1) {
            o->flags &= ~1;
            o->unk_28 |= 1;
        }
    }
    if (arg2 != 0) {
        if (!(o->flags & 2)) {
            o->flags |= 2;
            o->unk_28 |= 1;
        }
    } else {
        if (o->flags & 2) {
            o->flags &= ~2;
            o->unk_28 |= 1;
        }
    }
}

void func_001211C0(Obj_001211C0 *o, u8 arg1, u8 arg2)
{
    o->unk_30 = arg1;
    o->unk_31 = arg2;
    o->flags |= 8;
}

// probably the pad handler's constructor (it starts libpad): the one instance is published in D_006A66F8,
// and a failed scePadInit hangs rather than returning
Obj_001211E0 *func_001211E0(Obj_001211E0 *o)
{
    D_006A66F8 = o;
    if (scePadInit(0) == 0) {
        while (1) {}
    }
    o->unk_18 = 0;
    o->unk_0  = 0;
    o->unk_4  = 0;
    o->unk_8  = 0;
    o->unk_C  = 0;
    o->unk_10 = 0;
    o->unk_14 = 0;
    o->unk_1C = 0;
    func_00121250(o);
    return o;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00120A70", func_00121250);

/* Builds the table func_001215E0 looks entries up in: unk_10 elements constructed as an
   array (an array-new header of 0x10 bytes ahead of them), each set up with its index,
   then the two single entries at unk_20 (made with -1) and unk_24. */
void func_001213F0(Obj_001215E0 *o)
{
    s64 n;
    s32 i;
    Elem_001215E0 *e;

    if (o->unk_10 > 0) {
        n = o->unk_10;
        o->unk_1C = (Elem_001215E0 *)__construct_new_array(func_001006F0((s32)(n * 0x44 + 0x10)),
                                                           func_00120100, func_001201D0, 0x44, n);
    } else {
        o->unk_1C = 0;
    }

    for (i = 0; i < o->unk_10; i++) {
        func_00120270(o->unk_1C + i, i);
    }

    if ((e = (Elem_001215E0 *)__nw__FUi(0x44)) != 0) {
        func_00120160(e, -1);
    }
    o->unk_20 = e;

    if ((e = (Elem_001215E0 *)__nw__FUi(0x44)) != 0) {
        func_00120100(e);
    }
    o->unk_24 = e;
}

/* Unless bit 0x1 of flags is set, runs the three per-entry routines over every entry;
   then calls the second virtual member of each object on the list at unk_18. */
void func_001214F0(Obj_001216E0 *o)
{
    s32 i;
    Sub_001214F0 *p;

    if ((o->flags & 1) == 0) {
        for (i = 0; i < o->count; i++) {
            func_00120A70(&o->unk_14[i]);
            func_00120C00(&o->unk_14[i]);
            func_00120E30(&o->unk_14[i]);
        }
    }

    for (p = o->unk_18; p != 0; p = p->unk_C) {
        p->m1();
    }
}

/* Entry lookup by index: an index outside 0..count-1 gives no entry. */
Sub_001216E0 *func_001215A0(Obj_001216E0 *o, s32 i)
{
    if (i < 0 || i >= o->count) {
        return 0;
    }
    return o->unk_14 + i;
}

/* Element lookup by index: -1 selects the special entry at unk_20, an index outside
   -1..unk_10-1 falls back to the entry at unk_24. */
Elem_001215E0 *func_001215E0(Obj_001215E0 *o, s32 i)
{
    if (i < -1 || i >= o->unk_10) {
        return o->unk_24;
    }
    if (i == -1) {
        return o->unk_20;
    }
    return o->unk_1C + i;
}

INCLUDE_ASM("asm/nonmatchings/game_00/unit_00120A70", func_00121640);

/* Passes entry i of unk_14 to func_001211C0 with the two byte arguments; an index
   outside 0..count-1 does nothing, the same range test as func_001215A0. The entry is
   probably the object func_001211C0 declares on its own (both carry a flag word at +0x28). */
void func_00121690(Obj_001216E0 *o, s32 i, u8 arg2, u8 arg3)
{
    if (i < 0 || i >= o->count) {
        return;
    }
    func_001211C0((Obj_001211C0 *)(o->unk_14 + i), arg2, arg3);
}

/* When bit 0 of unk_0 is set: scePadInit, then scePadPortOpen for each of the
   unk_10 entries, hanging on a failure; the bit is cleared afterwards. */
void func_001216E0(Obj_001216E0 *o)
{
    s32 port;
    s32 slot;
    s32 i;

    if (o->flags & 1) {
        if (scePadInit(0) == 0) {
            while (1) {
            }
        }
        for (i = 0; i < o->count; i++) {
            port = o->unk_14[i].unk_14;
            slot = o->unk_14[i].unk_18;
            func_00120A50(&o->unk_14[i]);
            if (scePadPortOpen(port, slot, o->unk_14[i].unk_3C) == 0) {
                printf(gFormat_69B3C0);
                while (1) {
                }
            }
        }
        o->flags &= ~1;
    }
}

}
