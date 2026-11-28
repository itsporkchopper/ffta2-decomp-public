#include "event_script_scene_state.h"


u16 EventScript_GetPendingSceneRequest(void)
{
    return gEventScriptSceneTransitionAndResourceStateStorage.pendingSceneRequest;
}
