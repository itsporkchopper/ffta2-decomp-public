#include "types.h"
extern void *UnitActor_EnqueueCommand(void *a, void *n);
typedef struct { u8 p[0x10]; u8 kind; u8 f11; u16 f12; u8 pause; } TaskPauseCommandAccess;
void UnitActor_QueueBattleTaskPause(void *manager, void *actor, u8 pause)
{
    TaskPauseCommandAccess *command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = 0xa;
    command->pause = pause;
}
