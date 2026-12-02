#include "types.h"
#include "unit_actor.h"
extern void UnitActor_ProcessCommandQueue(u8 *, u32 *);
void UnitActorManager_ProcessCommandQueues(UnitActorManager *actorManager)
{
    UnitActor *n = actorManager->activeActorHead;
    goto cond;
body:
    UnitActor_ProcessCommandQueue((u8 *)actorManager, (u32 *)n);
    n = n->next;
cond:
    if (n != 0) goto body;
}
