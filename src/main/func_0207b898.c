#include "types.h"

extern void *func_020427b8(u32);
extern void func_02009594(void *, u32, u32);
extern u32 func_020416a4(u32);
extern u32 func_020415a0(u32, void *);

void *func_0207b898(u8 *a)
{
    u32 *p = func_020427b8(0x48);
    func_02009594(p, 0, 0x48);
    p[3] = func_020416a4(*(u32 *)(a + 0x14));
    *(u32 *)(a + 0x14) = func_020415a0(*(u32 *)(a + 0x14), p);
    return p;
}
