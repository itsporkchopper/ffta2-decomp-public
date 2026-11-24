#include "types.h"
extern void *UnitActor_EnqueueCommand(void *a, void *n);
typedef struct { u8 p[0x10]; u8 kind; u8 facing; u16 flags; u16 delaySteps; u16 soundEffectId; } O;
void UnitActor_QueueSoundEffect(void *manager, void *actor, u16 soundEffectId, u16 delaySteps)
{
    O *command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = 9;
    command->delaySteps = 0;
    command->flags = 1;
    command->facing = 0;
    command->soundEffectId = soundEffectId;
    command->delaySteps = delaySteps;
}
