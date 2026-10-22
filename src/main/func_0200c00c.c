#include "types.h"

typedef struct O {
    u8 pad0[0x1c];
    u32 flags;
    u8 pad20[8];
    u32 f28, f2c, f30, f34, f38, f3c, f40, f44, f48, f4c, f50;
} O;

extern void func_0200ba20(void);
extern void func_0200ba3c(void);

BOOL func_0200c00c(O *o, u32 a, u32 b, u32 c, u32 d, u32 e, void *f, void *g)
{
    o->f28 = a;
    o->f30 = c;
    o->f3c = b;
    o->f2c = b;
    o->f38 = e;
    o->f40 = d;
    o->f34 = d;
    if (f == 0) {
        o->f48 = (u32)func_0200ba20;
    } else {
        o->f48 = (u32)f;
    }
    if (g == 0) {
        o->f4c = (u32)func_0200ba3c;
    } else {
        o->f4c = (u32)g;
    }
    o->f50 = o->f48;
    o->f44 = 0;
    o->flags |= 2;
    return 1;
}
