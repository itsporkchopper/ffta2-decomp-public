#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptStartCommonEffectArgumentFormat[];
extern u32 Unit_GetProperty(s32, s32);
extern u32 EfxCommon_CreateInstance(u32, u8 *, s32, s32);
extern void EfxCommon_StartSequence(u32, s32);
typedef struct { u8 pad[0x208]; u32 result; } BattleScriptVmAccess;
s32 BattleScriptNative_StartCommonEffect(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vmView = vmContext;
    s32 secondUnitKey, firstUnitKey, c, sequenceIndex;
    u32 firstUnitProperty;
    u8 unitPropertyBytes[1];
    ScriptVm_ReadArguments(vmView, gBattleScriptStartCommonEffectArgumentFormat, &firstUnitKey, &secondUnitKey, &c, &sequenceIndex);
    if (firstUnitKey == 0) firstUnitProperty = 1; else firstUnitProperty = Unit_GetProperty(firstUnitKey, 2) & 0xff;
    unitPropertyBytes[0] = Unit_GetProperty(secondUnitKey, 2);
    vmView->result = EfxCommon_CreateInstance(firstUnitProperty, unitPropertyBytes, 1, c);
    EfxCommon_StartSequence(vmView->result, sequenceIndex);
    return 2;
}
