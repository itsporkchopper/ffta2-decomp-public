#include "types.h"

extern u32 vsnprintf(char *buf, u32 size, const char *fmt, void *ap);

u32 sprintf(char *buf, const char *fmt, ...)
{
    void *ap = (void *)(((u32)&fmt & ~3) + 4);
    return vsnprintf(buf, -1, fmt, ap);
}
