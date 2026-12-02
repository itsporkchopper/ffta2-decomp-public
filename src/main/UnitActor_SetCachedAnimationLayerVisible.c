#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern UnitActorAnimationCacheEntry *List_FindByKey(void *node, u32 key);

void UnitActor_SetCachedAnimationLayerVisible(UnitActor *actor, u16 resourceId, u32 animationId, u32 layerIndex, u32 visible)
{
    u32 cacheKey = animationId | (resourceId << 16);
    UnitActorAnimationCacheEntry *entry = List_FindByKey(actor->animationCacheList1, cacheKey);
    if (entry != 0) {
        if (visible != 0) {
            entry->animation->layers[layerIndex].layerFlags &= ~SPRITE_ANIMATION_LAYER_FLAG_HIDDEN;
        } else {
            entry->animation->layers[layerIndex].layerFlags |= SPRITE_ANIMATION_LAYER_FLAG_HIDDEN;
        }
    }
    entry = List_FindByKey(actor->animationCacheList0, cacheKey);
    if (entry == 0) return;
    if (visible != 0) {
        entry->animation->layers[layerIndex].layerFlags &= ~SPRITE_ANIMATION_LAYER_FLAG_HIDDEN;
    } else {
        entry->animation->layers[layerIndex].layerFlags |= SPRITE_ANIMATION_LAYER_FLAG_HIDDEN;
    }
}
