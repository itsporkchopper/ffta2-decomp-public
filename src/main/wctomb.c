#include "types.h"

typedef struct Ops {
    u32 f0;
    s32 (*conv)(void *, u32);
} Ops;

extern struct { u32 a; u32 b; Ops *ops; } gMslCurrentLocale;

s32 wctomb(void *buf, u32 ch)
{
    return gMslCurrentLocale.ops->conv(buf, ch);
}
