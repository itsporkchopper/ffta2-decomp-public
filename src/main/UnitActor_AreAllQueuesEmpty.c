#include "types.h"
#include "unit_actor.h"
extern u32 UnitActor_IsQueueEmpty(u32 *);
u32 UnitActor_AreAllQueuesEmpty(UnitActorManager *actorManager)
{
    UnitActor *actor = actorManager->activeActorHead;
    goto cond;
body:
    if (UnitActor_IsQueueEmpty((u32 *)actor) == 0) return 0;
    actor = actor->next;
cond:
    if (actor != 0) goto body;
    return 1;
}
