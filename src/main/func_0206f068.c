#include "types.h"
extern u8 *func_020672ec(void);
void func_0206f068(void)
{
    *(u32 *)(func_020672ec() + 0xc930) &= ~0x20;
}
