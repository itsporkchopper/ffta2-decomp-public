#include "types.h"
#include "unit_actor.h"
BOOL UnitActor_IsWaitingForTask(UnitActor *actor)
{
    if (actor->commandHead == 0) return 0;
    return actor->commandHead->kind == UNIT_ACTOR_COMMAND_KIND_WAIT_TASK;
}
