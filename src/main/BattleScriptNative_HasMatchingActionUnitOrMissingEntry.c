#include "battle_action.h"
#include "script_vm.h"
extern const char gBattleScriptNativeHasMatchingActionUnitOrMissingEntryArgumentFormatStorage[];
typedef struct { u8 pad[8]; void *actionContext; u8 pad2[2]; u8 actionUnitEntryCount : 4; u8 hi : 4; } BattleScriptContextAccess;
extern BattleUnitResult *Battle_GetActionUnitEntryByIndex(void *, s32);
s32 BattleScriptNative_HasMatchingActionUnitOrMissingEntry(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 unit;
    BattleScriptContextAccess *context;
    s32 i;
    context = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeHasMatchingActionUnitOrMissingEntryArgumentFormatStorage, &unit);
    i = 0;
    vmView->intResult = 0;
    goto cond;
body:
    {
        BattleUnitResult *actionUnitEntry = Battle_GetActionUnitEntryByIndex(context->actionContext, i);
        if (actionUnitEntry == 0 || (actionUnitEntry != 0 && actionUnitEntry->unit == unit)) { vmView->intResult = 1; goto done; }
    }
    i++;
cond:
    if (i < context->actionUnitEntryCount) goto body;
done:
    return 2;
}
