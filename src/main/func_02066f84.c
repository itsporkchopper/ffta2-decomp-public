#include "types.h"
extern u8 *func_020b4e18(u32 a, u32 b);
u32 func_02066f84(u32 a, u32 b)
{
    u8 *r = func_020b4e18(a, 1);
    if (r == 0)
        return 0;
    return (r + b)[0x3c];
}
