#include "types.h"
extern u32 func_020b4e18(u32 o, s32 k);
BOOL func_0206346c(u32 o)
{
    if (func_020b4e18(o, 0x1f) < 0xa) return 0;
    return func_020b4e18(o, 0x29) == 0x368;
}
