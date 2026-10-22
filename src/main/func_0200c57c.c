#include "types.h"

typedef struct O {
    u8 pad0[0x24];
    s32 f24;
    s32 f28;
    s32 f2c;
} O;

BOOL func_0200c57c(O *o, s32 p, s32 mode)
{
    switch (mode) {
    case 0:
        p += o->f24;
        break;
    case 1:
        p += o->f2c;
        break;
    case 2:
        p += o->f28;
        break;
    default:
        return 0;
    }
    if (p < o->f24) {
        p = o->f24;
    }
    if (p > o->f28) {
        p = o->f28;
    }
    o->f2c = p;
    return 1;
}
