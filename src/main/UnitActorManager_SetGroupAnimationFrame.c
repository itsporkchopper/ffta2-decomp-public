#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern void UnitActor_SetAnimationFrame(UnitActor *, u32);
extern void SpriteAnim_SetFrame(SpriteAnimation *, u32);

#pragma opt_common_subs off
void UnitActorManager_SetGroupAnimationFrame(UnitActorManager *manager, u32 frame)
{
    u32 frame16;
    s32 projectionAnimationEntryIndex;
    if (manager->projectionActor == 0) return;
    UnitActor_SetAnimationFrame(manager->projectionActor, (u16)frame);
    frame16 = frame << 16;
    projectionAnimationEntryIndex = 0;
    frame16 >>= 16;
    goto cond;
body:
    if (manager->projectionAnimationEntries[projectionAnimationEntryIndex] != 0) {
        SpriteAnim_SetFrame(manager->projectionAnimationEntries[projectionAnimationEntryIndex]->animation, frame16);
    }
    projectionAnimationEntryIndex++;
cond:
    if (projectionAnimationEntryIndex < 5) goto body;
}
