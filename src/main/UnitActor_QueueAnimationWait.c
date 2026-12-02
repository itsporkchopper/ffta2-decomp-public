#include "types.h"
#include "unit_actor.h"
extern UnitActorCommand *UnitActor_PrependCommand(void *manager, void *actor);
extern UnitActorCommand *UnitActor_EnqueueCommand(void *actorManager, void *actor);
void UnitActor_QueueAnimationWait(void *manager, void *actor, s32 prepend)
{
    UnitActorCommand *(*insertCommand)(void *, void *);
    UnitActorCommand *command;
    if (prepend != 0) insertCommand = UnitActor_PrependCommand; else insertCommand = UnitActor_EnqueueCommand;
    command = insertCommand(manager, actor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_WAIT_ANIMATION;
    command->animationWait.unk_14 = 0;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    command->facing = 0;
}
