#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern void UnitActor_SetAnimationPaused(UnitActor *, u32);
extern void SpriteAnim_SetPaused(SpriteAnimation *, u32);

void UnitActorManager_SetAnimationGroupPaused(UnitActorManager *manager, u32 paused)
{
    s32 linkedAnimationEntryIndex;
    if (manager->projectionActor == 0) return;
    UnitActor_SetAnimationPaused(manager->projectionActor, paused);
    linkedAnimationEntryIndex = 0;
    goto cond;
body:
    if (manager->projectionAnimationEntries[linkedAnimationEntryIndex] != 0) {
        SpriteAnim_SetPaused(manager->projectionAnimationEntries[linkedAnimationEntryIndex]->animation, paused);
    }
    linkedAnimationEntryIndex++;
cond:
    if (linkedAnimationEntryIndex < 5) goto body;
}
