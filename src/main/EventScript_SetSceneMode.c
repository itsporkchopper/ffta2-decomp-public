#include "event_script_scene_state.h"


void EventScript_SetSceneMode(u8 sceneMode)
{
    gEventScriptSceneTransitionAndResourceStateStorage.sceneMode = sceneMode;
}
