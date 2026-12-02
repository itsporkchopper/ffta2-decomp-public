#include "types.h"
#include "unit_actor.h"
extern void UnitActor_QueueStateAnimationTransition(UnitActorManager *, UnitActor *, u32, u32);
void UnitActorManager_QueueStateAnimationTransitions(UnitActorManager *actorManager, u32 pauseAtFirstFrame, u32 useCurrentAnimationId)
{
    UnitActor *unitActor = actorManager->activeActorHead;
    goto cond;
body:
    UnitActor_QueueStateAnimationTransition(actorManager, unitActor, pauseAtFirstFrame, useCurrentAnimationId);
    unitActor = unitActor->next;
cond:
    if (unitActor != 0) goto body;
}
