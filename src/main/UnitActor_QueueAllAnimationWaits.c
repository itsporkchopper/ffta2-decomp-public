#include "types.h"
#include "unit_actor.h"
extern void UnitActor_QueueAnimationWait(void *manager, void *n, s32 prepend);
void UnitActor_QueueAllAnimationWaits(UnitActorManager *actorManager)
{
    UnitActor *actor = actorManager->activeActorHead;
    goto cond;
body:
    UnitActor_QueueAnimationWait(actorManager, actor, 0);
    actor = actor->next;
cond:
    if (actor != 0) goto body;
}
