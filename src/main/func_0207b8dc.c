#include "types.h"

extern void *func_020427b8(u32);
extern void func_02009594(void *, u32, u32);
extern u32 func_020416a4(u32);
extern u32 func_020415a0(u32, void *);

void *func_0207b8dc(u8 *a, s32 b, s32 c)
{
    u32 *p = func_020427b8(0x17c);
    func_02009594(p, 0, 0x17c);
    if (b != 0) {
        p[3] = func_020416a4(*(u32 *)(a + 0x40));
        *(u32 *)(a + 0x40) = func_020415a0(*(u32 *)(a + 0x40), p);
    } else if (c != 0) {
        p[3] = func_020416a4(*(u32 *)(a + 0x44));
        *(u32 *)(a + 0x44) = func_020415a0(*(u32 *)(a + 0x44), p);
    } else {
        p[3] = func_020416a4(*(u32 *)(a + 0x3c));
        *(u32 *)(a + 0x3c) = func_020415a0(*(u32 *)(a + 0x3c), p);
    }
    return p;
}
