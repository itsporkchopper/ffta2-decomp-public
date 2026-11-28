#include "types.h"

extern u32 SpriteAnim_CollectLayerEvents(void *eventValuesOut, void *animation, u32 layerIndex);

u32 SpriteAnim_CollectFirstLayerEvents(void *eventValuesOut, void *animation)
{
    return SpriteAnim_CollectLayerEvents(eventValuesOut, animation, 0);
}
