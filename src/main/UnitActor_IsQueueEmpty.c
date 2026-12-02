#include "types.h"
#include "unit_actor.h"
u32 UnitActor_IsQueueEmpty(UnitActor *actor)
{
    return actor->commandHead == 0;
}
