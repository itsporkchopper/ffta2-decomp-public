#include "types.h"

static inline BOOL t(u32 *p)
{
    return (*p & 0x200) != 0;
}

BOOL func_0203ec08(u8 *o)
{
    return t((u32 *)(o + 0x144));
}
