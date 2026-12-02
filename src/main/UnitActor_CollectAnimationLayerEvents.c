#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern u32 SpriteAnim_CollectLayerEvents(u32, SpriteAnimation *animation, s32 layerIndex);

u32 UnitActor_CollectAnimationLayerEvents(u32 eventValuesOut, UnitActor *actor, s32 layerIndex)
{
    if (actor->animationEntry == 0) return 0;
    return SpriteAnim_CollectLayerEvents(eventValuesOut, actor->animationEntry->animation, layerIndex);
}
