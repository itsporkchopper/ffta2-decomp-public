#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern u32 UnitActor_ResolveAnimationResource(UnitActor *actor, u32 animationId, s32 useAlternateResource);
extern UnitActorAnimationCacheEntry *List_FindByKey(void *node, u32 key);
extern u32 SpriteAnim_RequestLayerResourceChange(void *manager, SpriteAnimation *animation, u32 layerIndex, u32 resourceId, u32 animationId, u32 preloadFrameGraphics, u32 useAuxiliaryGraphicsBuffer);

u32 UnitActor_RequestCachedAnimationLayerChange(UnitActorManager *actorManager, UnitActor *actor, u32 layerIndex, u32 cachedAnimationId, u16 replacementResourceId, u16 replacementAnimationId, u32 skipFrameGraphicsPreload, u32 useAuxiliaryGraphicsBuffer, u32 sharedLayerKeyEnabled)
{
    u32 cacheKey;
    UnitActorAnimationCacheEntry *entry;
    u32 resourceId = UnitActor_ResolveAnimationResource(actor, cachedAnimationId, (actor->flags & 4) != 0);
    cacheKey = cachedAnimationId | (resourceId << 16);
    entry = List_FindByKey(actor->animationCacheList0, cacheKey);
    if (entry == 0) {
        entry = List_FindByKey(actor->animationCacheList1, cacheKey);
    }
    if (entry == 0) return 0;
    if (sharedLayerKeyEnabled != 0) {
        entry->animation->flags |= SPRITE_ANIMATION_FLAG_SHARED_LAYER_KEY;
    } else {
        entry->animation->flags &= ~SPRITE_ANIMATION_FLAG_SHARED_LAYER_KEY;
    }
    return SpriteAnim_RequestLayerResourceChange((void *)actorManager->spriteAnimManager, entry->animation, layerIndex, replacementResourceId, replacementAnimationId, skipFrameGraphicsPreload == 0, useAuxiliaryGraphicsBuffer);
}
