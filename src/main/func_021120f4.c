#include "types.h"

extern void func_02112054(void *s);
extern void func_0201db30(s32 a, void *f, u32 b, u32 c);

void func_021120f4(void)
{
    func_0201db30(3, func_02112054, 0x1000, 0xbc);
}
