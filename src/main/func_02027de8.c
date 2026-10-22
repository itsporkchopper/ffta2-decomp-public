#include "types.h"

extern u32 func_020f9bbc(u32 h);
extern u32 func_02025178(u32 h);
extern u32 func_02021930(u32 h);
extern u32 func_020236b4(u32 h);

u32 func_02027de8(u32 h)
{
    if (h == 0xffffffff) {
        return func_020f9bbc(h);
    }
    switch ((h >> 28) & 0xf) {
    case 1:
        return func_02025178(h);
    case 2:
        return func_02021930(h);
    case 3:
        return func_020236b4(h);
    default:
        return 0;
    }
}
