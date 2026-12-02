#include "types.h"
#include "sprite_instance.h"

void SpriteInstance_SetScale(SpriteInstance *instance, u32 scaleX, u32 scaleY)
{
    instance->scaleX = scaleX;
    instance->scaleY = scaleY;
}
