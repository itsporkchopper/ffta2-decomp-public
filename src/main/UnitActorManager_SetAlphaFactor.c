#include "types.h"
#include "unit_actor.h"
void UnitActorManager_SetAlphaFactor(UnitActorManager *actorManager, u32 alphaFactor)
{
    UnitActor *unitActor = actorManager->activeActorHead;
    goto cond;
body:
    if (!(unitActor->flags & 0x40)) unitActor->alphaFactor = (u8)alphaFactor;
    unitActor = unitActor->next;
cond:
    if (unitActor != 0) goto body;
}
