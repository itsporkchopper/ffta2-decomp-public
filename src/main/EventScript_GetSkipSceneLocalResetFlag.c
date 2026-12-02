#include "event_script_runtime_state.h"
s32 EventScript_GetSkipSceneLocalResetFlag(void)
{
    return gEventScriptState.sceneControlFlags.signedBits.skipSceneLocalResetFlag;
}
