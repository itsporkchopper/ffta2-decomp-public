#include "types.h"
#include "unit_actor.h"
extern UnitActorCommand *UnitActor_FindFreeCommand(u32);
extern u32 List_Append(u32, UnitActorCommand *);
UnitActorCommand *UnitActor_EnqueueCommand(u32 actorManager, UnitActor *actor)
{
    UnitActorCommand *command = UnitActor_FindFreeCommand(actorManager);
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    actor->commandHead = (void *)List_Append((u32)actor->commandHead, command);
    return command;
}
