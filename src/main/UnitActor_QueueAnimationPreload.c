#include "types.h"
extern void *UnitActor_EnqueueCommand(void *a, void *n);
typedef struct { u8 p[0x10]; u8 kind; u8 f11; u16 f12; u16 animationId; } AnimationPreloadCommandAccess;
void UnitActor_QueueAnimationPreload(void *manager, void *actor, u16 animationId)
{
    AnimationPreloadCommandAccess *command;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = 0xd;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = 3;
    command->animationId = animationId;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = 0xd;
}
