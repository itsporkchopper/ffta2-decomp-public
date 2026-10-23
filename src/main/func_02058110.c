#include "types.h"

extern u32 func_020b4e18(u32, u32);
extern u32 func_020b6140(u32, u32);

static inline BOOL bit(u32 h) { return (func_020b4e18(h, 8) & 1) != 0; }

u16 func_02058110(u32 h)
{
    if (bit(h)) {
        return func_020b6140(h, 0x55);
    }
    return func_020b6140(h, 0x53);
}
