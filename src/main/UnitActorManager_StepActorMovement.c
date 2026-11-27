#include "types.h"

extern s32 UnitActor_StepMovementCommands(void);
extern s32 EventScript_IsQueueActive(void);
extern s32 UnitActorManager_UpdateMovementAvoidanceOffsets(s32 a, s32 b);

s32 UnitActorManager_StepActorMovement(s32 a, s32 b)
{
    s32 r = UnitActor_StepMovementCommands();
    if (EventScript_IsQueueActive() == 0) {
        if (UnitActorManager_UpdateMovementAvoidanceOffsets(a, b) == 0) return 0;
    }
    return r;
}
