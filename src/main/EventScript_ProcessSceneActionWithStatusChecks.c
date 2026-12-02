#include "save_data.h"
extern s32 EventScript_ProcessSceneAction(s32);
extern s32 EventScript_ApplySceneUnitCountAndFlagChecks(s32);
extern SaveSceneLoadParameters *SaveData_GetSceneLoadParameters(void);
extern s32 EventScript_GetSceneCheckResult(void);
extern void EventScript_ClearQueueAndProcessSceneAction(void);
s32 EventScript_ProcessSceneActionWithStatusChecks(s32 sceneAction)
{
    s32 result;
    SaveSceneLoadParameters *sceneLoadParameters;
    result = 0;
    if (sceneAction != 0xe) result = EventScript_ProcessSceneAction(sceneAction);
    if (sceneAction <= 4) {
        if (sceneAction < 1) goto fail;
        if (sceneAction != 1 && sceneAction != 3 && sceneAction != 4) goto fail;
    } else if (sceneAction != 0xe) goto fail;
    result = EventScript_ApplySceneUnitCountAndFlagChecks(result);
    if (result != 0x10) goto fail;
    sceneLoadParameters = SaveData_GetSceneLoadParameters();
    if (EventScript_GetSceneCheckResult() == 2 && sceneLoadParameters->queuedActionMode != 0) {
        EventScript_ClearQueueAndProcessSceneAction();
        return 1;
    }
    return EventScript_ProcessSceneAction(5);
fail:
    return result;
}
