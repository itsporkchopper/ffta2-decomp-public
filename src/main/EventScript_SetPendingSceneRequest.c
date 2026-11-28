#include "event_script_scene_state.h"


void EventScript_SetPendingSceneRequest(u16 pendingSceneRequest)
{
    gEventScriptSceneTransitionAndResourceStateStorage.pendingSceneRequest = pendingSceneRequest;
}
