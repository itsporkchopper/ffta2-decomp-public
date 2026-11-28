#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativePassesActionUnitAbilityLearningStepGateArgumentFormat[];
typedef struct { u8 pad[8]; void *f8; } W;
typedef struct { u8 pad[0x208]; u32 f208; u8 pad2[0xc4]; W *f2d0; } S;
extern void *Battle_GetActionUnitEntryByIndex(void *, s32);
extern u32 BattleResult_PassesAbilityLearningStepGate(void *);
s32 BattleScriptNative_PassesActionUnitAbilityLearningStepGate(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    void *p;
    W *w = vmView->f2d0;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativePassesActionUnitAbilityLearningStepGateArgumentFormat, &a);
    p = Battle_GetActionUnitEntryByIndex(w->f8, a);
    if (p == 0) vmView->f208 = 0; else vmView->f208 = BattleResult_PassesAbilityLearningStepGate(p);
    return 2;
}
