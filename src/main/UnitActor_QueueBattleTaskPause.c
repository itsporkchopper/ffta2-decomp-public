#include "types.h"
#include "unit_actor.h"
extern UnitActorCommand *UnitActor_EnqueueCommand(void *actorManager, void *actor);
void UnitActor_QueueBattleTaskPause(void *manager, void *actor, u8 pause)
{
    UnitActorCommand *command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_BATTLE_TASK_PAUSE;
    command->battleTaskPause.pause = pause;
}
