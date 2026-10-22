#include "types.h"

extern void *func_0201aa7c(void *start, u32 end, u16 group);

void *func_0201aec4(u32 start, u32 size, u16 group)
{
    u32 end = (size + start) & ~3;

    start = (start + 3) & ~3;
    if (start > end || end - start < 0x4c) {
        return 0;
    }
    return func_0201aa7c((void *)start, end, group);
}
