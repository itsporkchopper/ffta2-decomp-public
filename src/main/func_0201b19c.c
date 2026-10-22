#include "types.h"

extern u32 func_0201b064(u32 h, u32 size, s32 align);
extern u32 func_0201b0c0(u32 h, u32 size, s32 align);

u32 func_0201b19c(u32 h, u32 size, s32 align)
{
    if (size == 0) {
        size = 1;
    }
    size = (size + 3) & ~3;
    if (align >= 0) {
        return func_0201b064(h + 0x24, size, align);
    }
    return func_0201b0c0(h + 0x24, size, -align);
}
