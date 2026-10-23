#include "types.h"

static inline BOOL t(u32 *p)
{
    return (*p & 0x80) != 0;
}

BOOL func_0203ec1c(u8 *o)
{
    return t((u32 *)(o + 0x144));
}
