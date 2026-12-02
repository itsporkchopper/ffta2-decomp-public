#include "types.h"
#include "unit_actor.h"
BOOL UnitActor_IsVisible(UnitActor *actor) { return (actor->instanceFlags & 1) != 0; }
