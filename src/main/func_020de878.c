#include "types.h"
#pragma opt_propagation off

typedef struct Child {
    u8 pad0[8];
    u32 f8_0 : 27;
    u32 f8_27 : 1;
} Child;

typedef struct Obj {
    u8 pad0[0x28];
    Child **f28;
    u32 f2c;
    u8 pad30[0x58];
    u32 f88_0 : 18;
    u32 f88_18 : 1;
} Obj;

static inline void setb(Child *c, u32 v)
{
    c->f8_27 = v;
}

void func_020de878(Obj *o, s32 flag)
{
    u32 i;
    u8 z;
    u8 one;
    u32 t;

    one = 1;
    t = (flag == 0);
    ((volatile Obj *)o)->f88_18 = t;
    i = 0;
    z = i;
    if (flag != 0) {
        goto c0;
    b0:
        o->f28[i]->f8_27 = z;
        i++;
    c0:
        if (i < o->f2c) goto b0;
    } else {
        goto c1;
    b1:
        o->f28[i]->f8_27 = one;
        i++;
    c1:
        if (i < o->f2c) goto b1;
    }
}
