#include "types.h"
extern void *UnitActor_PrependCommand(void *a, void *n);
extern void *UnitActor_EnqueueCommand(void *a, void *n);
typedef struct { u8 p[0x10]; u8 kind; u8 facing; u16 flags; u16 f14; } O;
void UnitActor_QueueAnimationWait(void *manager, void *actor, s32 prepend)
{
    void *(*insertCommand)(void *, void *);
    O *command;
    if (prepend != 0) insertCommand = UnitActor_PrependCommand; else insertCommand = UnitActor_EnqueueCommand;
    command = insertCommand(manager, actor);
    command->kind = 1;
    command->f14 = 0;
    command->flags = 1;
    command->facing = 0;
}
