#include "event_script_scene_state.h"


void EventScript_SetSceneTransitionState(s16 sceneTransitionState)
{
    gEventScriptSceneTransitionAndResourceStateStorage.sceneTransitionState = sceneTransitionState;
}
