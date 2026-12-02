#include "event_script_runtime_state.h"
s32 EventScript_GetBattleMenuHelpResumeFlag(void)
{
    return gEventScriptState.sceneControlFlags.signedBits.battleMenuHelpResumeFlag;
}
