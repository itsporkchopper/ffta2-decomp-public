#include "types.h"
extern u8 *func_020672ec(void);
void func_0206fc10(u32 a)
{
    if (func_020672ec() == 0) return;
    *(u32 *)(func_020672ec() + 0xc58c) = a;
}
