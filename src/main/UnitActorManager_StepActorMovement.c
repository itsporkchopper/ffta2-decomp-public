#include "types.h"

extern s32 func_0205f450(void);
extern s32 EventScript_IsQueueActive(void);
extern s32 func_02060588(s32 a, s32 b);

s32 UnitActorManager_StepActorMovement(s32 a, s32 b)
{
    s32 r = func_0205f450();
    if (EventScript_IsQueueActive() == 0) {
        if (func_02060588(a, b) == 0) return 0;
    }
    return r;
}
