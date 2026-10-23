#include "types.h"

typedef struct P {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
} P;

typedef struct O {
    u8 pad0[0x7c];
    P *f7c;
    u8 pad80[0x14];
    s16 f94;
    s16 f96;
    u8 pad98[0x0e];
    s16 fa6;
    s16 fa8;
} O;

s32 func_020b39dc(O *o)
{
    s32 a = -o->fa8;
    s32 b = -o->fa6;
    s16 x = a * o->f94;
    s16 y = b * o->f96;
    s32 r = 0;
    if (o->f7c->f1e != y) {
        o->f7c->f1e = y;
        r = 1;
    }
    if (o->f7c->f1c != x) {
        r = 1;
        o->f7c->f1c = x;
    }
    return r;
}
