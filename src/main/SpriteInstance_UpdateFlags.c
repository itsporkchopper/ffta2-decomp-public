#include "types.h"
#include "sprite_instance.h"

void SpriteInstance_UpdateFlags(SpriteInstance *instance, u32 clearMask, u32 setBits)
{
    u32 *flagsPtr = &instance->flags;
    u32 flags = *flagsPtr;
    flags &= ~clearMask;
    flags |= setBits;
    *flagsPtr = flags;
}
