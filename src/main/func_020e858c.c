#include "types.h"

typedef struct O { u8 pad[0x10]; u32 f10, f14; u16 f18; u16 pad2; u32 f1c, f20, f24, f28, f2c; } O;
extern void func_02030454(u32 p);

void func_020e858c(O *o)
{
    if (o->f20 != 0) {
        func_02030454(o->f20);
        o->f20 = 0;
    }
    if (o->f24 != 0) {
        func_02030454(o->f24);
        o->f24 = 0;
    }
    if (o->f28 != 0) {
        func_02030454(o->f28);
        o->f28 = 0;
    }
    if (o->f2c != 0) {
        func_02030454(o->f2c);
        o->f2c = 0;
    }
    o->f10 = 0;
    o->f14 = 0;
    o->f18 = 0;
    o->f1c = 0;
}
