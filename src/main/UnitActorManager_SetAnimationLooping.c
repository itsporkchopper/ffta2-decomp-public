#include "types.h"
#include "unit_actor.h"

extern void UnitActorManager_SetAnimationGroupLooping(UnitActorManager *, u32);
extern void UnitActor_SetAnimationLooping(UnitActor *, u32);

void UnitActorManager_SetAnimationLooping(UnitActorManager *actorManager, UnitActor *actor, u32 looping)
{
    if (actorManager->projectionActor == actor) {
        UnitActorManager_SetAnimationGroupLooping(actorManager, looping);
    } else {
        UnitActor_SetAnimationLooping(actor, looping);
    }
}
