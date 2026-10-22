#include "types.h"

typedef struct O {
    u8 pad0[0xc];
    u32 fc;
    u8 pad10[0x18];
    s32 f28;
    s32 f2c;
    u32 f30;
    s32 f34;
    s32 f38;
} O;

extern u32 func_0200bd48(O *, u32);
extern s32 func_0200c4ac(O *);

s32 func_0200c2b4(O *o, u32 a, s32 n, s32 z)
{
    s32 s = o->f2c;
    s32 r = o->f28 - s;
    s32 orig = n;

    o->f30 = a;
    if (n > r) {
        n = r;
    }
    if (n < 0) {
        n = 0;
    }
    o->f34 = orig;
    o->f38 = n;
    if (z == 0) {
        o->fc |= 4;
    }
    func_0200bd48(o, 0);
    if (z == 0) {
        if (func_0200c4ac(o) != 0) {
            n = o->f2c - s;
        } else {
            n = -1;
        }
    }
    return n;
}
