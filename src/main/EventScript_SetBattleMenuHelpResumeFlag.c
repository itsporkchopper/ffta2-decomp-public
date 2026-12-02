#include "event_script_runtime_state.h"
void EventScript_SetBattleMenuHelpResumeFlag(u8 battleMenuHelpResumeFlag)
{
    gEventScriptState.sceneControlFlags.bits.battleMenuHelpResumeFlag = battleMenuHelpResumeFlag;
}
