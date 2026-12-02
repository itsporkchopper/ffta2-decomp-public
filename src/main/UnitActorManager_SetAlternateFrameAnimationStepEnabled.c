#include "types.h"
#include "unit_actor.h"

extern void UnitActorManager_SetProjectionAlternateFrameStepEnabled(UnitActorManager *, UnitActor *, u32);
extern void UnitActor_SetAlternateFrameAnimationStepEnabled(UnitActor *, u32);

void UnitActorManager_SetAlternateFrameAnimationStepEnabled(UnitActorManager *actorManager, UnitActor *actor, u32 enabled)
{
    if (actorManager->projectionActor == actor) {
        UnitActorManager_SetProjectionAlternateFrameStepEnabled(actorManager, actor, enabled);
    } else {
        UnitActor_SetAlternateFrameAnimationStepEnabled(actor, enabled);
    }
}
