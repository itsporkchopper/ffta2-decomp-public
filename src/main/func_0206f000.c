#include "types.h"
extern u8 *func_020672ec(void);
void func_0206f000(u32 v)
{
    *(u32 *)(func_020672ec() + 0xc918) = v;
    *(u32 *)(func_020672ec() + 0xc930) |= 0x60;
}
