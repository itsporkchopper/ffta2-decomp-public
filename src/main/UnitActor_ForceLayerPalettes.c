#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

void UnitActor_ForceLayerPalettes(UnitActor *actor, u32 enabled)
{
    if (actor->animationEntry == 0) return;
    actor->animationEntry->animation->flags &= ~SPRITE_ANIMATION_FLAG_LAYER_PALETTES;
    if (enabled == 0) return;
    actor->animationEntry->animation->flags |= SPRITE_ANIMATION_FLAG_LAYER_PALETTES;
}
