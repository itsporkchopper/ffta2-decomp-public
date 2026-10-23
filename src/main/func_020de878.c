#include "types.h"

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
    u32 z;
    u32 one;
    u32 t;

    t = (flag == 0);
    o->f88_18 = t;
    i = 0;
    z = i;
    one = 1;
    if (flag != 0) {
        goto c0;
    b0:
        setb(o->f28[i], z);
        i++;
    c0:
        if (i < o->f2c) goto b0;
    } else {
        goto c1;
    b1:
        setb(o->f28[i], one);
        i++;
    c1:
        if (i < o->f2c) goto b1;
    }
}
