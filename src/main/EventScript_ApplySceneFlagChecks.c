#include "event_script_runtime_state.h"
extern s32 SaveData_GetFlag(s32);
void EventScript_ApplySceneFlagChecks(void)
{
    gEventScriptState.sceneCheckResult = 0;
    if (SaveData_GetFlag(0x61a) != 0) {
        gEventScriptState.sceneCheckResult = 2;
        return;
    }
    if (SaveData_GetFlag(0x61b) != 0) {
        gEventScriptState.sceneCheckResult = 1;
    }
}
