#include "types.h"
#include "unit_actor.h"
void UnitActor_QueueAnimationCommand(void *manager, UnitActorCommand *(*insertCommand)(void *, s32), s32 actor, u16 animationId, u8 facing, u32 flags)
{
    UnitActorCommand *command = insertCommand(manager, actor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_SWITCH_ANIMATION;
    command->animation.animationId = animationId;
    command->flags = flags | UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    command->facing = facing;
}
