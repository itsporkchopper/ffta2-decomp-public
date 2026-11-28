#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeIsCurrentEffectSequenceActiveArgumentFormat[];
extern s32 Efx_IsHandleSequenceActive(s32, s32);
s32 BattleScriptNative_IsCurrentEffectSequenceActive(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    u8 *t = *(u8 **)(vmView + 0x2d0);
    s32 a;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeIsCurrentEffectSequenceActiveArgumentFormat, &a);
    *(s32 *)(vmView + 0x208) = Efx_IsHandleSequenceActive(*(s32 *)(t + 0x110), a);
    return 2;
}
