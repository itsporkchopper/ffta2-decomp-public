#include "types.h"
#include "unit_actor.h"
void UnitActor_QueueAnimationCacheCleanup(void *manager, UnitActorCommand *(*insertCommand)(void *, s32), s32 actor, u16 animationId, u8 facing)
{
    UnitActorCommand *command = insertCommand(manager, actor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_ANIMATION_CACHE_CLEANUP;
    command->animation.animationId = animationId;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    command->facing = facing;
}
