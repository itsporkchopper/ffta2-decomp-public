#include "types.h"

extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_020072d4(void *);
extern u8 data_027e0000[];
extern u8 data_027e0060[];

#pragma opt_propagation off
void func_0200645c(u32 a, u32 b)
{
    u32 old = func_02008b2c();
    u8 *base;
    if (a != 0) {
        ((u32 *)data_027e0000)[0xffe] &= ~b;
    }
    func_02008b40(old);
    base = data_027e0000;
    if (b & ((u32 *)base)[0xffe]) {
        return;
    }
    do {
        func_020072d4(data_027e0060);
    } while (!(b & ((u32 *)base)[0xffe]));
}
