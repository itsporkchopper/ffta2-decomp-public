#include "script_vm.h"
extern const char gBattleScriptNativeIsCurrentEffectSequenceActiveArgumentFormat[];
extern s32 Efx_IsHandleSequenceActive(s32, s32);
s32 BattleScriptNative_IsCurrentEffectSequenceActive(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u8 *t = (u8 *)vmView->clientContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeIsCurrentEffectSequenceActiveArgumentFormat, &a);
    vmView->intResult = Efx_IsHandleSequenceActive(*(s32 *)(t + 0x110), a);
    return 2;
}
