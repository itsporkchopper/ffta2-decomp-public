#include "types.h"
#include "unit_actor.h"

extern void UnitActorManager_SetGroupAnimationFrame(UnitActorManager *, u32);
extern void UnitActor_SetAnimationFrame(UnitActor *, u32);

void UnitActorManager_SetAnimationFrame(UnitActorManager *manager, UnitActor *actor, u32 frame)
{
    if (manager->projectionActor == actor) {
        UnitActorManager_SetGroupAnimationFrame(manager, frame);
    } else {
        UnitActor_SetAnimationFrame(actor, (u16)frame);
    }
}
