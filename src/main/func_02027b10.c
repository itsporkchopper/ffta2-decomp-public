#include "types.h"

extern u32 func_020250f4(u32 h, u32 b);
extern u32 func_020218a4(u32 h, u32 b);
extern u32 func_020235d4(u32 h, u32 b);

u32 func_02027b10(u32 h, u32 b)
{
    switch ((h >> 28) & 0xf) {
    case 1:
        return func_020250f4(h, b);
    case 2:
        return func_020218a4(h, b);
    case 3:
        return func_020235d4(h, b);
    default:
        return 0;
    }
}
