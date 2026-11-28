#include "types.h"
extern void EventScript_SetSceneMode(s32);
s32 ScriptBuiltin_ResetSceneModeToZero(void *vmContext, u32 functionId)
{
    EventScript_SetSceneMode(0);
    return 2;
}
