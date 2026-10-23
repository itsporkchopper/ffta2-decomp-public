#include "types.h"
extern void *func_020b1888(void *p, u32 id);
extern void func_020e6550(void *p, s32 a, s32 b);
void func_020fd808(u8 *o)
{
    func_020e6550(func_020b1888(o + 0x24, 0), 0, 0);
}
