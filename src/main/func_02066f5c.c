#include "types.h"
extern u32 Unit_GetProperty(u32 a, u32 b);
static inline BOOL bit(u32 o)
{
    return (Unit_GetProperty(o, 8) & 1) != 0;
}
s32 func_02066f5c(u32 a)
{
    return bit(a) ? 2 : 1;
}
