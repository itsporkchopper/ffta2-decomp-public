#include "types.h"
#include "unit_actor.h"

BOOL UnitActor_IsFogEnabled(UnitActor *actor)
{
    return (actor->flags & 0x10) != 0;
}
