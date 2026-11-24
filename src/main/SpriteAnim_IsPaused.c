#include "types.h"

static inline BOOL t(u32 *p)
{
    return (*p & 0x200) != 0;
}

BOOL SpriteAnim_IsPaused(u8 *o)
{
    return t((u32 *)(o + 0x144));
}
