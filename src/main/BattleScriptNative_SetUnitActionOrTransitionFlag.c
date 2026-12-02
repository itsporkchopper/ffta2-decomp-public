#include "battle_context.h"
#include "script_vm.h"
extern const char gBattleScriptNativeSetUnitActionOrTransitionFlagArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
s32 BattleScriptNative_SetUnitActionOrTransitionFlag(void *vmContext, u32 functionId)
{
    s32 flagValue;
    ScriptVm_ReadArguments(vmContext, gBattleScriptNativeSetUnitActionOrTransitionFlagArgumentFormat, &flagValue);
    Battle_GetContext()->actorManager.frameSequenceState.unitActionOrTransitionFlag = flagValue;
    return 2;
}
