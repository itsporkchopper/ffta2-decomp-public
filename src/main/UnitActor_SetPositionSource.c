#include "types.h"
#include "unit_actor.h"
void UnitActor_SetPositionSource(UnitActor *actor, u32 positionSource) { actor->positionSource = (void *)positionSource; }
