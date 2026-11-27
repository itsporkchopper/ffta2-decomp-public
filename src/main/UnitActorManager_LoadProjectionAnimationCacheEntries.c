#include "types.h"
#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_loop_invariants off

typedef struct { u8 pad[0x144]; u32 animationFlags; } ProjectionCacheSpriteAnimationFlagsView;
typedef struct N { struct N *next; u8 pad[0x8]; u32 cacheKey; ProjectionCacheSpriteAnimationFlagsView *animation; } N;
typedef struct {
    u8 pad[0x2000];
    u8 pad2[0x5a0];
    N *activeActorHead;
    u32 spriteAnimationManager;
    N *projectionActor;
    u32 pad3[2];
    N *projectionCacheHeads[5];
} ProjectionCacheLoadManagerView;

extern const u16 gUnitActorProjectionSpriteResourceIds[];
extern u32 UnitActorManager_ResolveProjectionAnimationId(u32, u32);
extern N *List_FindByKey(N *, u32);
extern N *UnitActorManager_AcquireAnimationCacheEntry(ProjectionCacheLoadManagerView *, N *);
extern ProjectionCacheSpriteAnimationFlagsView *SpriteAnim_Create(u32, u32, u32, u32, u32);
extern void SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(ProjectionCacheSpriteAnimationFlagsView *, u32);
extern void SpriteAnim_SetPaused(ProjectionCacheSpriteAnimationFlagsView *, u32);
extern void SpriteAnim_AddToActiveList(u32, ProjectionCacheSpriteAnimationFlagsView *);
extern N *List_Prepend(N *, N *);
extern BOOL SpriteAnim_AreResourcesReady(ProjectionCacheSpriteAnimationFlagsView *);

BOOL UnitActorManager_LoadProjectionAnimationCacheEntries(ProjectionCacheLoadManagerView *actorManager, u32 resourceId, u32 animationId, u32 a3, u32 a4, u32 secondaryLayerPaletteLoadingEnabled)
{
    N *projectionEntries[5];
    N *acquiredEntry;
    BOOL allEntriesReady;
    u32 projectionAnimationId;
    N *createdEntry;
    const u16 *projectionResourceIds = gUnitActorProjectionSpriteResourceIds;
    N *recycleActor;
    s32 projectionIndex;
    if (resourceId != 0x91) return 1;
    allEntriesReady = 1;
    projectionIndex = 0;
    goto cond;
body:
    projectionAnimationId = UnitActorManager_ResolveProjectionAnimationId((u16)animationId, projectionIndex);
    projectionEntries[projectionIndex] = List_FindByKey(actorManager->projectionCacheHeads[projectionIndex], projectionAnimationId | (projectionResourceIds[projectionIndex] << 16));
    if (projectionEntries[projectionIndex] == 0) {
        allEntriesReady = 0;
        acquiredEntry = projectionEntries[projectionIndex] = UnitActorManager_AcquireAnimationCacheEntry(actorManager, 0);
        if (acquiredEntry == 0) {
            recycleActor = actorManager->activeActorHead;
            goto c2;
        b2:
            if (actorManager->projectionActor != recycleActor) {
                acquiredEntry = projectionEntries[projectionIndex] = UnitActorManager_AcquireAnimationCacheEntry(actorManager, recycleActor);
                if (acquiredEntry != 0) goto d2;
            }
            recycleActor = recycleActor->next;
        c2:
            if (recycleActor != 0) goto b2;
        d2:
            if (acquiredEntry == 0) goto next;
        }
        createdEntry = projectionEntries[projectionIndex];
        createdEntry->animation = SpriteAnim_Create(actorManager->spriteAnimationManager, projectionResourceIds[projectionIndex], projectionAnimationId, a3 == 0, a4);
        SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(createdEntry->animation, secondaryLayerPaletteLoadingEnabled);
        SpriteAnim_SetPaused(createdEntry->animation, 1);
        createdEntry->cacheKey = projectionAnimationId | (projectionResourceIds[projectionIndex] << 16);
        SpriteAnim_AddToActiveList(actorManager->spriteAnimationManager, createdEntry->animation);
        createdEntry->animation->animationFlags &= ~1;
        actorManager->projectionCacheHeads[projectionIndex] = List_Prepend(actorManager->projectionCacheHeads[projectionIndex], createdEntry);
    } else {
        if (SpriteAnim_AreResourcesReady(projectionEntries[projectionIndex]->animation) == 0) allEntriesReady = 0;
    }
next:
    projectionIndex++;
cond:
    if (projectionIndex < 5) goto body;
    return allEntriesReady;
}
