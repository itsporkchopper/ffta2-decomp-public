#include "types.h"
#include "unit_actor.h"

extern void UnitActorManager_SetAnimationGroupPaused(UnitActorManager *, u32);
extern void UnitActor_SetAnimationPaused(UnitActor *, u32);

void UnitActorManager_SetAnimationPaused(UnitActorManager *actorManager, UnitActor *actor, u32 paused)
{
    if (actorManager->projectionActor == actor) {
        UnitActorManager_SetAnimationGroupPaused(actorManager, paused);
    } else {
        UnitActor_SetAnimationPaused(actor, paused);
    }
}
