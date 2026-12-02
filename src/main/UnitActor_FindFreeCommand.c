#include "unit_actor.h"
#pragma opt_strength_reduction off
UnitActorCommand *UnitActor_FindFreeCommand(UnitActorManager *actorManager)
{
    u32 i = 0;
    goto cond;
body:
    if ((actorManager->commands[i].flags & UNIT_ACTOR_COMMAND_FLAG_IN_USE) == 0) {
        return &actorManager->commands[i];
    }
    i++;
cond:
    if (i < UNIT_ACTOR_COMMAND_COUNT) goto body;
    return 0;
}
