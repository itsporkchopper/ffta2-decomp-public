#include "types.h"

void SpriteInstance_SetAlpha(u8 *instance, u32 alpha)
{
    if (alpha > 0x1f) {
        alpha = 0x1f;
    }
    instance[0x3e] = alpha;
}
