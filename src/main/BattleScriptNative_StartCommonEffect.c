#include "efx_common.h"
#include "script_vm.h"
extern const char gBattleScriptStartCommonEffectArgumentFormat[];
extern u32 Unit_GetProperty(s32, s32);
extern void EfxCommon_StartSequence(u32, s32);
s32 BattleScriptNative_StartCommonEffect(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 secondUnitKey, firstUnitKey, sequenceResourceIndex, sequenceIndex;
    u8 firstUnitProperty;
    u8 unitPropertyBytes[1];
    ScriptVm_ReadArguments(vmView, gBattleScriptStartCommonEffectArgumentFormat, &firstUnitKey, &secondUnitKey,
        &sequenceResourceIndex, &sequenceIndex);
    if (firstUnitKey == 0) firstUnitProperty = 1; else firstUnitProperty = Unit_GetProperty(firstUnitKey, 2);
    unitPropertyBytes[0] = Unit_GetProperty(secondUnitKey, 2);
    vmView->intResult = EfxCommon_CreateInstance(firstUnitProperty, unitPropertyBytes, 1, (u32)sequenceResourceIndex);
    EfxCommon_StartSequence(vmView->intResult, sequenceIndex);
    return 2;
}
