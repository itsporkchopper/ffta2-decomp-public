#include "types.h"
extern u32 func_020e4ed4(u8 *o, u32 type, u32 key);

u32 func_020e51f0(u8 *o, u32 k)
{
    u32 r = func_020e4ed4(o, 0, k);
    if (r != 0) return r;
    return func_020e4ed4(o, 1, k);
}
