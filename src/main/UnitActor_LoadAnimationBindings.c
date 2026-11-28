#include "types.h"

typedef struct { u8 pad[0x150]; u8 *instances; } SpriteInstanceListAccess;
typedef struct AnimationCacheEntryAccess { struct AnimationCacheEntryAccess *next; u8 pad[0xc]; SpriteInstanceListAccess *animation; } AnimationCacheEntryAccess;
typedef struct ActorAnimationAccess { u8 pad[0x74]; AnimationCacheEntryAccess *animationEntry; u8 pad2[0x62]; u16 actorFlags; } ActorAnimationAccess;
typedef struct {
    u8 pad[0x2000];
    u8 pad2[0x5ac];
    u8 *projectionInstances;
    AnimationCacheEntryAccess **projectionAnimationEntries;
    AnimationCacheEntryAccess *projectionCacheHeads[5];
} ActorProjectionManagerAccess;

extern u32 UnitActor_LoadAnimationCacheEntry(ActorProjectionManagerAccess *, ActorAnimationAccess *, u32, u32, u32, u32, u32, u32, u32, u32);
extern void UnitActorManager_SetAnimationPaused(ActorProjectionManagerAccess *, ActorAnimationAccess *, u32);
extern AnimationCacheEntryAccess *UnitActor_FindCacheEntryWithoutInstance(ActorAnimationAccess *);
extern u8 *List_FindByKey(u8 *, u8 *);
extern u8 *List_Remove(u8 *, u8 *);
extern u8 *List_Append(u8 *, u8 *);
extern void *UnitActor_GetUnit(ActorAnimationAccess *);
extern u32 Unit_UsesThreeByTwoFootprint(void *);
extern void SpriteAnim_DetachInstance(SpriteInstanceListAccess *, u8 *);
extern void SpriteAnim_AttachInstance(SpriteInstanceListAccess *, u8 *);

#pragma opt_common_subs off
#pragma opt_strength_reduction off
u32 UnitActor_LoadAnimationBindings(ActorProjectionManagerAccess *manager, ActorAnimationAccess *actor, u32 animationId, u32 b, u32 preloadMode, u32 p5, u8 direction, u32 p7, u32 paletteUpdatesEnabled)
{
    u32 loadStatus;
    AnimationCacheEntryAccess *attachedEntry;
    s32 i;
    AnimationCacheEntryAccess *entryCursor;
    u32 instanceOffset;
    if (actor->actorFlags & 0x100) {
        loadStatus = UnitActor_LoadAnimationCacheEntry(manager, actor, animationId, b, preloadMode, p5, direction, (actor->actorFlags & 4) != 0, p7, paletteUpdatesEnabled);
    } else {
        loadStatus = UnitActor_LoadAnimationCacheEntry(manager, actor, animationId, b, preloadMode, p5, direction, (actor->actorFlags & 4) != 0, p7, paletteUpdatesEnabled);
        if (p5 != 0) {
            UnitActor_LoadAnimationCacheEntry(manager, actor, animationId, b, 1, p5, direction, (actor->actorFlags & 4) == 0, p7, paletteUpdatesEnabled);
        }
    }
    if (preloadMode != 0) return loadStatus;
    if (loadStatus != 0) UnitActorManager_SetAnimationPaused(manager, actor, 0);
    if (actor->animationEntry != 0) {
        if (actor->animationEntry->animation->instances == 0) {
            attachedEntry = UnitActor_FindCacheEntryWithoutInstance(actor);
            if (attachedEntry != 0) {
                attachedEntry->animation->instances = List_Remove(attachedEntry->animation->instances, (u8 *)actor + 0x1c);
            }
            actor->animationEntry->animation->instances = (u8 *)actor + 0x1c;
        } else if (List_FindByKey(actor->animationEntry->animation->instances, (u8 *)actor + 0x1c) == 0) {
            attachedEntry = UnitActor_FindCacheEntryWithoutInstance(actor);
            if (attachedEntry != 0) {
                attachedEntry->animation->instances = List_Remove(attachedEntry->animation->instances, (u8 *)actor + 0x1c);
            }
            actor->animationEntry->animation->instances = List_Append(actor->animationEntry->animation->instances, (u8 *)actor + 0x1c);
        }
    }
    if (Unit_UsesThreeByTwoFootprint(UnitActor_GetUnit(actor)) != 0) {
        i = 0;
        goto cond;
    body:
        if (manager->projectionAnimationEntries[i] != 0) {
            instanceOffset = i * 0x54;
            if (List_FindByKey(manager->projectionAnimationEntries[i]->animation->instances, manager->projectionInstances + instanceOffset) == 0) {
                entryCursor = manager->projectionCacheHeads[i];
                goto icond;
            ibody:
#ifdef BUGFIX
                if (List_FindByKey(entryCursor->animation->instances, manager->projectionInstances + instanceOffset) != 0) {
                    SpriteAnim_DetachInstance(entryCursor->animation, manager->projectionInstances + instanceOffset);
                }
#else
                //! @bug The search checks only the cache head and can leave the projection attached to its previous animation.
                if (List_FindByKey(manager->projectionCacheHeads[i]->animation->instances, manager->projectionInstances + instanceOffset) != 0) {
                    SpriteAnim_DetachInstance(manager->projectionCacheHeads[i]->animation, manager->projectionInstances + instanceOffset);
                }
#endif
                entryCursor = entryCursor->next;
            icond:
                if (entryCursor != 0) goto ibody;
                SpriteAnim_AttachInstance(manager->projectionAnimationEntries[i]->animation, manager->projectionInstances + instanceOffset);
            }
        }
        i++;
    cond:
        if (i < 5) goto body;
    }
    return loadStatus;
}
