#include "types.h"
#include "unit_actor.h"
BOOL UnitActor_IsHideMarked(UnitActor *unitActor) { return (unitActor->flags & 0x4000) != 0; }
