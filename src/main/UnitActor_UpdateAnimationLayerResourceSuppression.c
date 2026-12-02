#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern u32 UnitActor_IsBaseOrFlagAnimationId(u32);

#pragma opt_strength_reduction off
void UnitActor_UpdateAnimationLayerResourceSuppression(UnitActor *actor, UnitActorAnimationCacheEntry *entry, u32 animationId)
{
    s32 i = 0;
    goto cond;
body:
    *(u16 *)((u8 *)&entry->animation->layers[0].layerFlags + i * SPRITE_ANIMATION_LAYER_SIZE) &= ~SPRITE_ANIMATION_LAYER_FLAG_NO_RESOURCE_UPDATES;
    if (actor->flags & 0x400) {
        if (UnitActor_IsBaseOrFlagAnimationId(animationId) == 0) {
            *(u16 *)((u8 *)&entry->animation->layers[0].layerFlags + i * SPRITE_ANIMATION_LAYER_SIZE) |= SPRITE_ANIMATION_LAYER_FLAG_NO_RESOURCE_UPDATES;
        }
    }
    i++;
cond:
    if (i < 4) goto body;
}
#pragma opt_strength_reduction reset
