#include "types.h"
typedef struct { u8 p[0x10]; u8 kind; u8 facing; u16 flags; u16 animationId; } O;
void UnitActor_QueueAnimationCommand(void *manager, O *(*insertCommand)(void *, s32), s32 actor, u16 animationId, u8 facing, u32 flags)
{
    O *command = insertCommand(manager, actor);
    command->kind = 0;
    command->animationId = animationId;
    command->flags = flags | 1;
    command->facing = facing;
}
