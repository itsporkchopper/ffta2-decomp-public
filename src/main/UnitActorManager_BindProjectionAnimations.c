#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
#include "unit_projection_footprint_tables.h"
extern u32 UnitActorManager_ResolveProjectionAnimationId(u32, u32);
extern UnitActorAnimationCacheEntry *List_FindByKey(UnitActorAnimationCacheEntry *, u32);
extern UnitActorAnimationCacheEntry *List_Remove(UnitActorAnimationCacheEntry *, UnitActorAnimationCacheEntry *);
extern UnitActorAnimationCacheEntry *List_Prepend(UnitActorAnimationCacheEntry *, UnitActorAnimationCacheEntry *);
extern void SpriteAnim_TransferRenderState(u32, SpriteAnimation *, SpriteAnimation *);
extern void UnitActor_ApplyAnimationDirection(UnitActor *, UnitActorAnimationCacheEntry *, u32, u32);
extern void SpriteAnim_SetLayerPaletteUploadsSuppressed(SpriteAnimation *, u32, u32);

#pragma opt_lifetimes off
void UnitActorManager_BindProjectionAnimations(UnitActorManager *manager, UnitActor *actor, u32 resourceId, u32 animationId)
{
    s32 i;
    s32 firstLayerIndex;
    u32 animationId16;
    UnitActorAnimationCacheEntry *entry;
    const u16 *projectionResourceIds = gUnitActorProjectionSpriteResourceIds.projectionSpriteResourceIds;
    if (resourceId != 0x91) return;
    animationId16 = animationId;
    animationId16 <<= 16;
    animationId16 >>= 16;
    i = 0;
    firstLayerIndex = i;
    goto cond;
body:
    entry = List_FindByKey(manager->projectionCacheHeads[i], UnitActorManager_ResolveProjectionAnimationId(animationId16, i) | (projectionResourceIds[i] << 16));
    manager->projectionCacheHeads[i] = List_Remove(manager->projectionCacheHeads[i], entry);
    manager->projectionCacheHeads[i] = List_Prepend(manager->projectionCacheHeads[i], entry);
    if (manager->projectionAnimationEntries[i] != 0) {
        manager->projectionAnimationEntries[i]->animation->flags &= ~SPRITE_ANIMATION_FLAG_ENABLED;
        SpriteAnim_TransferRenderState(manager->spriteAnimManager, entry->animation, manager->projectionAnimationEntries[i]->animation);
    }
    entry->animation->flags |= SPRITE_ANIMATION_FLAG_ENABLED;
    entry->animation->flags &= ~SPRITE_ANIMATION_FLAG_FINISHED;
    UnitActor_ApplyAnimationDirection(actor, entry, 0, 0);
    SpriteAnim_SetLayerPaletteUploadsSuppressed(entry->animation, firstLayerIndex, 1);
    manager->projectionAnimationEntries[i] = entry;
    i++;
cond:
    if (i < 5) goto body;
}
