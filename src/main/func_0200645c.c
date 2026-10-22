#include "types.h"

extern void func_02008b2c(void);
extern void func_02008b40(void);
extern void func_020072d4(void *);
extern u8 data_027e0000[];
extern u8 data_027e0060[];

void func_0200645c(u32 a, u32 b)
{
    func_02008b2c();
    if (a != 0) {
        *(u32 *)(data_027e0000 + 0x3ff8) &= ~b;
    }
    func_02008b40();
    if (b & *(u32 *)(data_027e0000 + 0x3ff8)) {
        return;
    }
    do {
        func_020072d4(data_027e0060);
    } while (!(b & *(u32 *)(data_027e0000 + 0x3ff8)));
}
