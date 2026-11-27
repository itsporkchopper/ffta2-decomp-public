#include "types.h"

typedef struct { u8 pad[0x144]; u32 animationFlags; } SpriteAnimationFlagsAccess;
typedef struct AnimationCacheEntryAccess { struct AnimationCacheEntryAccess *next; u8 pad[0xc]; SpriteAnimationFlagsAccess *animation; } AnimationCacheEntryAccess;
typedef struct {
    u8 pad[0x2000];
    u8 pad2[0x5a4];
    u32 spriteManager;
    u8 pad3[0x8];
    AnimationCacheEntryAccess **projectionAnimationEntries;
    AnimationCacheEntryAccess *projectionCacheHeads[5];
} ActorProjectionManagerAccess;

extern const u16 gUnitActorProjectionSpriteResourceIds[];
extern u32 UnitActorManager_ResolveProjectionAnimationId(u32, u32);
extern AnimationCacheEntryAccess *List_FindByKey(AnimationCacheEntryAccess *, u32);
extern AnimationCacheEntryAccess *List_Remove(AnimationCacheEntryAccess *, AnimationCacheEntryAccess *);
extern AnimationCacheEntryAccess *List_Prepend(AnimationCacheEntryAccess *, AnimationCacheEntryAccess *);
extern void SpriteAnim_TransferRenderState(u32, SpriteAnimationFlagsAccess *, SpriteAnimationFlagsAccess *);
extern void UnitActor_ApplyAnimationDirection(void *, AnimationCacheEntryAccess *, u32, u32);
extern void SpriteAnim_SetLayerPaletteUploadsSuppressed(SpriteAnimationFlagsAccess *, u32, u32);

#pragma opt_lifetimes off
void UnitActorManager_BindProjectionAnimations(ActorProjectionManagerAccess *manager, void *actor, u32 resourceId, u32 animationId)
{
    s32 i;
    s32 firstLayerIndex;
    u32 animationId16;
    AnimationCacheEntryAccess *entry;
    const u16 *projectionResourceIds = gUnitActorProjectionSpriteResourceIds;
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
        manager->projectionAnimationEntries[i]->animation->animationFlags &= ~1;
        SpriteAnim_TransferRenderState(manager->spriteManager, entry->animation, manager->projectionAnimationEntries[i]->animation);
    }
    entry->animation->animationFlags |= 1;
    entry->animation->animationFlags &= ~0x80;
    UnitActor_ApplyAnimationDirection(actor, entry, 0, 0);
    SpriteAnim_SetLayerPaletteUploadsSuppressed(entry->animation, firstLayerIndex, 1);
    manager->projectionAnimationEntries[i] = entry;
    i++;
cond:
    if (i < 5) goto body;
}
