#include "types.h"
typedef struct { u8 p[0x10]; u8 kind; u8 facing; u16 flags; u16 animationId; } AnimationCommandAccess;
void UnitActor_QueueAnimationCacheCleanup(void *manager, AnimationCommandAccess *(*insertCommand)(void *, s32), s32 actor, u16 animationId, u8 facing)
{
    AnimationCommandAccess *command = insertCommand(manager, actor);
    command->kind = 2;
    command->animationId = animationId;
    command->flags = 1;
    command->facing = facing;
}
