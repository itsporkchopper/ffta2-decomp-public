#include "event_script_runtime_state.h"
void EventScript_SetSceneResumeFlag(u8 sceneResumeFlag)
{
    gEventScriptState.sceneControlFlags.bits.sceneResumeFlag = sceneResumeFlag;
}
