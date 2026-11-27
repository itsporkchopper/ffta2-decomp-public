#include "types.h"
extern void EventScript_SetSceneMode(s32);
s32 ScriptBuiltin_ResetSceneModeToZero(void)
{
    EventScript_SetSceneMode(0);
    return 2;
}
