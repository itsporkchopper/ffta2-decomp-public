#include "types.h"

extern u8 *func_020672ec(void);

u32 func_020b58bc(void)
{
    return *(u32 *)(func_020672ec() + 0xc918);
}
