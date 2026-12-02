#include "types.h"
#include "unit_actor.h"
extern s32 UnitActorManager_StepActorMovement(void *actorManager, UnitActor *n);
void UnitActorManager_StepPendingMovements(UnitActorManager *actorManager)
{
    UnitActor *n = actorManager->activeActorHead;
    goto cond;
body:
    if (n->flags & 2) {
        if (UnitActorManager_StepActorMovement(actorManager, n) != 0) n->flags &= ~2;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
