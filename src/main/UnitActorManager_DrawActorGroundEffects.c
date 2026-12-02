#include "types.h"
#include "unit_actor.h"
extern void UnitActor_DrawGroundEffects(UnitActorManager *, UnitActor *);
void UnitActorManager_DrawActorGroundEffects(UnitActorManager *manager)
{
    UnitActor *unitActor = manager->activeActorHead;
    goto cond;
body:
    UnitActor_DrawGroundEffects(manager, unitActor);
    unitActor = unitActor->next;
cond:
    if (unitActor != 0) goto body;
}
