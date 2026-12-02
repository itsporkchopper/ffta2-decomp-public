#include "event_script_runtime_state.h"
s32 EventScript_GetSceneResumeFlag(void)
{
    return gEventScriptState.sceneControlFlags.signedBits.sceneResumeFlag;
}
