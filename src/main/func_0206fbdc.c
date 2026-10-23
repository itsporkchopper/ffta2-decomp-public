#include "types.h"
extern u8 *func_020672ec(void);
void func_0206fbdc(u32 a, u32 b)
{
    if (func_020672ec() == 0) return;
    *(u32 *)(func_020672ec() + 0xc584) = a;
    *(u32 *)(func_020672ec() + 0xc588) = b;
}
