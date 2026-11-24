#include "types.h"

void SpriteInstance_UpdateFlags(u8 *instance, u32 clearMask, u32 setBits)
{
    u32 *flagsPtr = (u32 *)(instance + 0x10);
    u32 flags = *flagsPtr;
    flags &= ~clearMask;
    flags |= setBits;
    *flagsPtr = flags;
}
