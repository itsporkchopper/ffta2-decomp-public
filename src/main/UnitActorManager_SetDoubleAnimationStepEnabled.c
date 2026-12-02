#include "types.h"
#include "unit_actor.h"

extern void UnitActorManager_SetProjectionDoubleStepEnabled(UnitActorManager *, UnitActor *, u32);
extern void UnitActor_SetDoubleAnimationStepEnabled(UnitActor *, u32);

void UnitActorManager_SetDoubleAnimationStepEnabled(UnitActorManager *manager, UnitActor *actor, u32 enabled)
{
    if (manager->projectionActor == actor) {
        UnitActorManager_SetProjectionDoubleStepEnabled(manager, actor, enabled);
    } else {
        UnitActor_SetDoubleAnimationStepEnabled(actor, enabled);
    }
}
