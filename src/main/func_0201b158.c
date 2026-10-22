#include "types.h"

extern u32 func_0201b01c(u32 start, u32 end, u32 b);

u32 func_0201b158(u32 start, u32 size, u32 b)
{
    u32 end = (size + start) & ~3;
    start = (start + 3) & ~3;
    if (start > end || end - start < 0x30) {
        return 0;
    }
    return func_0201b01c(start, end, b);
}
