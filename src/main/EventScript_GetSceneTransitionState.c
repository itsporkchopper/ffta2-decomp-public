#include "event_script_scene_state.h"


s16 EventScript_GetSceneTransitionState(void)
{
    return gEventScriptSceneTransitionAndResourceStateStorage.sceneTransitionState;
}
