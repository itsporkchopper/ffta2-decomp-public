#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinHasRecordedNonzeroBattleScriptReturnArgumentFormat[];
s32 ScriptBuiltin_HasRecordedNonzeroBattleScriptReturn(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinHasRecordedNonzeroBattleScriptReturnArgumentFormat, &a);
    vmView->intResult = (Battle_GetContext()->battleFlags & 8) ? 1 : 0;
    return 2;
}
