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

static inline void setc(Child *c, u32 v)
{
    c->f8_27 = v;
}

static inline void seto(Obj *o, u32 v)
{
    o->f88_18 = v;
}

void func_020de878(Obj *o, s32 flag)
{
    u32 i;

    seto(o, flag == 0);
    i = 0;
    if (flag != 0) {
        for (; i < o->f2c; i++) {
            setc(o->f28[i], 0);
        }
    } else {
        for (; i < o->f2c; i++) {
            setc(o->f28[i], 1);
        }
    }
}
