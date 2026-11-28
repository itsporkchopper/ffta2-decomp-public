#include "event_script_scene_state.h"


u8 EventScript_GetSceneMode(void)
{
    return gEventScriptSceneTransitionAndResourceStateStorage.sceneMode;
}
