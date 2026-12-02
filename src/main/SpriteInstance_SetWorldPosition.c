#include "types.h"
#include "sprite_instance.h"

void SpriteInstance_SetWorldPosition(SpriteInstance *instance, u16 worldX, u16 worldHeight, u16 worldZ)
{
    instance->worldXBits = worldX;
    instance->worldHeightBits = worldHeight;
    instance->worldZBits = worldZ;
}
