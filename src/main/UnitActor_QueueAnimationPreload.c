#include "types.h"
#include "unit_actor.h"
extern UnitActorCommand *UnitActor_EnqueueCommand(void *actorManager, void *actor);
void UnitActor_QueueAnimationPreload(void *manager, void *actor, u16 animationId)
{
    UnitActorCommand *command;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_WAIT_SPRITE_LOADS;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_PRELOAD_ANIMATION;
    command->animation.animationId = animationId;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_WAIT_SPRITE_LOADS;
}
