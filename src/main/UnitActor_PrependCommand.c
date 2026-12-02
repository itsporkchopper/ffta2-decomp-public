#include "types.h"
#include "unit_actor.h"
extern UnitActorCommand *UnitActor_FindFreeCommand(u32);
extern u32 List_Prepend(u32, UnitActorCommand *);
UnitActorCommand *UnitActor_PrependCommand(u32 actorManager, UnitActor *actor)
{
    UnitActorCommand *command = UnitActor_FindFreeCommand(actorManager);
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    *(u32 *)&actor->commandHead = List_Prepend(*(u32 *)&actor->commandHead, command);
    return command;
}
