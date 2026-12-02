#include "types.h"
#include "script_vm.h"
#include "battle_action.h"
extern const char gScriptBuiltinSetAiReferenceComparisonCommandModeEnabledArgumentFormat[];
s32 ScriptBuiltin_SetAiReferenceComparisonCommandModeEnabled(void *vmContext, u32 functionId)
{
    s32 enableRequest;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinSetAiReferenceComparisonCommandModeEnabledArgumentFormat, &enableRequest);
    if (enableRequest != 0) {
        gBattleCurrentUnitAiRuntime[0]->referenceComparisonCommandMode = 1;
    } else {
        gBattleCurrentUnitAiRuntime[0]->referenceComparisonCommandMode = 0;
    }
    return 2;
}
