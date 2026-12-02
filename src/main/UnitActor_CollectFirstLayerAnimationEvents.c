#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern u32 SpriteAnim_CollectFirstLayerEvents(u32, SpriteAnimation *animation);

u32 UnitActor_CollectFirstLayerAnimationEvents(u32 eventValuesOut, UnitActor *actor)
{
    if (actor->animationEntry == 0) return 0;
    return SpriteAnim_CollectFirstLayerEvents(eventValuesOut, actor->animationEntry->animation);
}
