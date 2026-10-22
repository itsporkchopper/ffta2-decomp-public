#include "types.h"

extern u32 func_02013ef4(char *buf, u32 size, const char *fmt, void *ap);

u32 func_02013f5c(char *buf, const char *fmt, ...)
{
    void *ap = (void *)(((u32)&fmt & ~3) + 4);
    return func_02013ef4(buf, -1, fmt, ap);
}
