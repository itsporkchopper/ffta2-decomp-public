#include "types.h"
#include "script_vm.h"
#include "battle_action.h"
extern const char gScriptBuiltinSetAiSecondAbilitySelectionEnabledArgumentFormat[];
s32 ScriptBuiltin_SetAiSecondAbilitySelectionEnabled(void *vm, u32 functionId)
{
    s32 enabled;
    ScriptVm_ReadArguments(vm, gScriptBuiltinSetAiSecondAbilitySelectionEnabledArgumentFormat, &enabled);
    if (enabled != 0) {
        gBattleCurrentUnitAiRuntime[0]->secondAbilitySelectionEnabled = 1;
    } else {
        gBattleCurrentUnitAiRuntime[0]->secondAbilitySelectionEnabled = 0;
    }
    return 2;
}
