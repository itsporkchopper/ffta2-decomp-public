#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptNativePassesActionUnitAbilityLearningStepGateArgumentFormat[];
typedef struct { u8 pad[8]; void *actionContext; } W;
extern void *Battle_GetActionUnitEntryByIndex(void *, s32);
extern u32 BattleResult_PassesAbilityLearningStepGate(void *);
s32 BattleScriptNative_PassesActionUnitAbilityLearningStepGate(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 entryIndex;
    void *actionUnitEntry;
    W *clientContext = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativePassesActionUnitAbilityLearningStepGateArgumentFormat, &entryIndex);
    actionUnitEntry = Battle_GetActionUnitEntryByIndex(clientContext->actionContext, entryIndex);
    if (actionUnitEntry == 0) vmView->intResult = 0; else vmView->intResult = BattleResult_PassesAbilityLearningStepGate(actionUnitEntry);
    return 2;
}
