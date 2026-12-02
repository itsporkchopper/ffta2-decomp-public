#include "types.h"
#include "unit_actor.h"

BOOL UnitActor_ArePaletteUpdatesEnabled(UnitActor *actor)
{
    return (actor->flags & 8) == 0;
}
