#include "event_script_runtime_state.h"
void EventScript_SetSkipSceneLocalResetFlag(u8 skipSceneLocalResetFlag)
{
    gEventScriptState.sceneControlFlags.bits.skipSceneLocalResetFlag = skipSceneLocalResetFlag;
}
