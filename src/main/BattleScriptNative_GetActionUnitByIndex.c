#include "battle_action.h"
typedef struct { u8 pad[8]; void *actionContext; } V;
#include "script_vm.h"
extern const char gBattleScriptNativeGetActionUnitByIndexArgumentFormatStorage[];
extern BattleUnitResult *Battle_GetActionUnitEntryByIndex(void *, s32);
s32 BattleScriptNative_GetActionUnitByIndex(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 entryIndex;
    BattleUnitResult *actionUnitEntry;
    V *clientContext = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetActionUnitByIndexArgumentFormatStorage, &entryIndex);
    actionUnitEntry = Battle_GetActionUnitEntryByIndex(clientContext->actionContext, entryIndex);
    vmView->intResult = actionUnitEntry == 0 ? 0 : actionUnitEntry->unit;
    return 2;
}
