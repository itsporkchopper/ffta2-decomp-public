#include "types.h"

static inline BOOL t(u32 *p)
{
    return (*p & 0x400) != 0;
}

BOOL SpriteAnim_IsLooping(u8 *o)
{
    return t((u32 *)(o + 0x144));
}
