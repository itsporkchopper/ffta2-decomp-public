#include "types.h"

extern void func_02009650(void *src, void *dst, u32 n);

void func_020b92c4(u8 *a, u8 *b)
{
    func_02009650(b + 0x10, a + 0x44, 10);
    *(u16 *)(a + 0x4e) = *(u16 *)(b + 4);
    *(u16 *)(a + 0x50) = *(u16 *)(b + 6);
}
