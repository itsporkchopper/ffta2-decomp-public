#include "event_script_runtime_state.h"
#include "save_data.h"
extern s32 SaveData_GetFlag(s32);
extern SaveSceneLoadParameters *SaveData_GetSceneLoadParameters(void);
extern s32 Battle_CountUnitMatches(s32, s32, s32, s32);
s32 EventScript_ApplySceneUnitCountAndFlagChecks(s32 defaultResult)
{
    u32 sceneUnitCheckMode;
    SaveSceneLoadParameters *sceneLoadParameters = SaveData_GetSceneLoadParameters();
    sceneUnitCheckMode = 0;
    if (sceneLoadParameters != 0) sceneUnitCheckMode = sceneLoadParameters->sceneUnitCheckMode;
    gEventScriptState.sceneCheckResult = 0;
    if (SaveData_GetFlag(0x61a) != 0 || Battle_CountUnitMatches(1, 1, 1, 1) <= 0) {
        gEventScriptState.sceneCheckResult = 2;
        return 0x10;
    }
    switch (sceneUnitCheckMode) {
    case 0:
    case 8:
        if (Battle_CountUnitMatches(2, 1, 1, 1) <= 0) {
            gEventScriptState.sceneCheckResult = 1;
            return 0x10;
        }
        break;
    case 1:
    case 10:
        if (Battle_CountUnitMatches(8, 1, 1, 1) <= 0) {
            gEventScriptState.sceneCheckResult = 1;
            return 0x10;
        }
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 9:
        break;
    default:
        goto ret;
    }
    if (SaveData_GetFlag(0x61b) != 0) {
        gEventScriptState.sceneCheckResult = 1;
        return 0x10;
    }
ret:
    return defaultResult;
}
