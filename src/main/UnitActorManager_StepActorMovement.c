#include "types.h"

extern s32 UnitActor_StepMovementCommands(u8 *actorManager, void *actor);
extern s32 EventScript_IsQueueActive(void);
extern s32 UnitActorManager_UpdateMovementAvoidanceOffsets(s32 a, s32 b);

s32 UnitActorManager_StepActorMovement(s32 actorManager, s32 actor)
{
    s32 movementStepComplete = UnitActor_StepMovementCommands((u8 *)actorManager, (void *)actor);
    if (EventScript_IsQueueActive() == 0) {
        if (UnitActorManager_UpdateMovementAvoidanceOffsets(actorManager, actor) == 0) return 0;
    }
    return movementStepComplete;
}
