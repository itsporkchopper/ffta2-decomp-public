#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
extern u32 UnitActorManager_ResolveProjectionAnimationId(u32 animationId, s32 projectionIndex);
extern UnitActorAnimationCacheEntry *List_FindByKey(UnitActorAnimationCacheEntry *node, u32 k);
extern UnitActorAnimationCacheEntry *List_Remove(UnitActorAnimationCacheEntry *l, UnitActorAnimationCacheEntry *n);
extern void SpriteAnim_Release(u32 manager, SpriteAnimation *animation);
extern void MI_CpuFill8(void *a, s32 b, s32 c);
#include "unit_projection_footprint_tables.h"

#pragma opt_strength_reduction off
#pragma opt_common_subs off
void UnitActorManager_ReleaseProjectionAnimationCacheEntries(UnitActorManager *actorManager, u32 animationId)
{
    s32 i;
    const u16 *projectionResourceIds;
    if (actorManager->projectionActor == 0) return;
    i = 0;
    projectionResourceIds = gUnitActorProjectionSpriteResourceIds.projectionSpriteResourceIds;
    goto cond;
body:
    if (actorManager->projectionCacheHeads[i] != 0) {
        UnitActorAnimationCacheEntry *entry = List_FindByKey(actorManager->projectionCacheHeads[i], UnitActorManager_ResolveProjectionAnimationId(animationId, i) | (projectionResourceIds[i] << 16));
        UnitActorAnimationCacheEntry **boundEntries = actorManager->projectionAnimationEntries;
        if (boundEntries[i] == entry) boundEntries[i] = 0;
        if (entry != 0) {
            actorManager->projectionCacheHeads[i] = List_Remove(actorManager->projectionCacheHeads[i], entry);
            SpriteAnim_Release(actorManager->spriteAnimManager, entry->animation);
            MI_CpuFill8(entry, 0, sizeof(UnitActorAnimationCacheEntry));
        }
    }
    i++;
cond:
    if (i < 5) goto body;
}
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
