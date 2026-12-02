#include "types.h"
#include "unit_actor.h"
extern void UnitActor_SetColor(void *actor, s32 color);
void UnitActor_ResetLinkedListColors(UnitActorManager *actorManager)
{
    UnitActor *actor = actorManager->activeActorHead;
    goto cond;
body:
    UnitActor_SetColor(actor, 0x7fff);
    actor = actor->next;
cond:
    if (actor != 0) goto body;
}
