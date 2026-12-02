#include "types.h"
#include "unit_actor.h"
extern UnitActorCommand *UnitActor_EnqueueCommand(void *actorManager, void *actor);
void UnitActor_QueueSoundEffect(void *manager, void *actor, u16 soundEffectId, u16 delaySteps)
{
    UnitActorCommand *command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_SOUND_EFFECT;
    command->soundEffect.delaySteps = 0;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    command->facing = 0;
    command->soundEffect.soundEffectId = soundEffectId;
    command->soundEffect.delaySteps = delaySteps;
}
