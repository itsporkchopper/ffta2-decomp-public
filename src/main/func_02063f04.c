#include "types.h"
typedef struct { u8 pad[0xda]; u16 f; } O;
extern u32 func_0205d820(O *);
extern u32 func_020635d0(u32, u32);
extern void func_0205967c(O *, u32);
extern void func_02059694(O *, u32);
extern u32 func_02063e38(u32);
void func_02063f04(O *o)
{
    u32 r4 = func_0205d820(o);
    u32 r;
    o->f &= ~0x1c00;
    if (func_020635d0(r4, 9) != 0 || func_020635d0(r4, 0x18) != 0) {
        o->f |= 0x400;
    }
    if (func_020635d0(r4, 0xe) != 0) {
        func_0205967c(o, 1);
        func_02059694(o, 0);
    }
    if (func_020635d0(r4, 0xb) != 0) {
        o->f |= 0x100;
    } else {
        o->f &= ~0x100;
    }
    r = func_02063e38(r4);
    if (r == 1) goto one;
    if (r == 2) o->f |= 0x1000;
    return;
one:
    o->f |= 0x800;
}
