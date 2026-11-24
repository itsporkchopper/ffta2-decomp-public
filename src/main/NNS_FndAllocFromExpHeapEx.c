#include "types.h"

extern u32 func_0201ac70(void *h, u32 size, u32 align);
extern u32 func_0201ad24(void *h, u32 size, u32 align);

u32 NNS_FndAllocFromExpHeapEx(void *h, u32 size, s32 align)
{
    if (size == 0) {
        size = 1;
    }
    size = (size + 3) & ~3;
    if (align >= 0) {
        return func_0201ac70(h, size, align);
    }
    return func_0201ad24(h, size, -align);
}
