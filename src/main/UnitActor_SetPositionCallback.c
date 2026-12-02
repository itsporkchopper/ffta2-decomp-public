#include "types.h"
#include "unit_actor.h"
void UnitActor_SetPositionCallback(UnitActor *actor, u32 positionCallback)
{
    actor->positionCallback = (void *)positionCallback;
}
