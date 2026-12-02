#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern void SpriteAnim_SetLayerPaused(SpriteAnimation *animation, s32 layerIndex, s32 paused);

void UnitActor_SetAnimationLayerPaused(UnitActor *actor, s32 layerIndex, s32 paused)
{
    if (actor->animationEntry == 0) return;
    SpriteAnim_SetLayerPaused(actor->animationEntry->animation, layerIndex, paused);
}
