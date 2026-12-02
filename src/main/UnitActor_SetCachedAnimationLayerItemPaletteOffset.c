#include "item_data.h"
#include "sprite_resource.h"
#include "unit_actor.h"
extern u32 UnitActor_ResolveAnimationResource(UnitActor *actor, u32 animationId, s32 useAlternateResource);
extern UnitActorAnimationCacheEntry *List_FindByKey(void *node, u32 key);
void UnitActor_SetCachedAnimationLayerItemPaletteOffset(UnitActor *actor, u32 animationId, s32 itemId, s32 layerIndex, s32 c)
{
    ItemDataRecord *itemData = ItemData_GetRecord(itemId);
    UnitActorAnimationCacheEntry *entry;
    u32 cacheKey;
    cacheKey = animationId | (UnitActor_ResolveAnimationResource(actor, animationId, c) << 16);
    entry = List_FindByKey(actor->animationCacheList1, cacheKey);
    if (entry == 0) entry = List_FindByKey(actor->animationCacheList0, cacheKey);
    if (entry == 0) return;
    entry->animation->layers[layerIndex].paletteIndexOffset = itemData->unk_07;
    entry->animation->layers[layerIndex].layerFlags |= SPRITE_ANIMATION_LAYER_FLAG_OWN_PALETTE;
}
