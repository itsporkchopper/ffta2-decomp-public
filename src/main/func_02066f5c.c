#include "types.h"
extern u32 func_020b4e18(u32 a, u32 b);
static inline BOOL bit(u32 o)
{
    return (func_020b4e18(o, 8) & 1) != 0;
}
s32 func_02066f5c(u32 a)
{
    return bit(a) ? 2 : 1;
}
