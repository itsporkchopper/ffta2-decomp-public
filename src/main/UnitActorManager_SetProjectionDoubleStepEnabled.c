#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern void UnitActor_SetDoubleAnimationStepEnabled(UnitActor *, u32);

void UnitActorManager_SetProjectionDoubleStepEnabled(UnitActorManager *actorManager, UnitActor *actor, u32 enabled)
{
    s32 i;
    UnitActor_SetDoubleAnimationStepEnabled(actor, enabled);
    i = 0;
    goto cond;
body:
    if (actorManager->projectionAnimationEntries[i] != 0) {
        actorManager->projectionAnimationEntries[i]->animation->flags &= ~SPRITE_ANIMATION_FLAG_DOUBLE_STEP;
        if (enabled != 0) {
            actorManager->projectionAnimationEntries[i]->animation->flags |= SPRITE_ANIMATION_FLAG_DOUBLE_STEP;
        }
    }
    i++;
cond:
    if (i < 5) goto body;
}
