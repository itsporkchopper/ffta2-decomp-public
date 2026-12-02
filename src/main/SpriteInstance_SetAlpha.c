#include "types.h"
#include "sprite_instance.h"

void SpriteInstance_SetAlpha(SpriteInstance *instance, u32 alpha)
{
    if (alpha > 0x1f) {
        alpha = 0x1f;
    }
    instance->alpha = alpha;
}
