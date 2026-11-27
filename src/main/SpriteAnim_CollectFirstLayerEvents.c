#include "types.h"

extern u32 SpriteAnim_CollectLayerEvents(void *a, void *b, u32 c);

u32 SpriteAnim_CollectFirstLayerEvents(void *a, void *b)
{
    return SpriteAnim_CollectLayerEvents(a, b, 0);
}
