#include "script_vm.h"
extern const char gBattleScriptNativeWaitEffectSequenceArgumentFormat[];
extern s32 Efx_IsHandleSequenceActive(s32, s32);
typedef struct V { u8 pad[0xc]; void (*yield)(s32); } V;
s32 BattleScriptNative_WaitEffectSequence(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    V **clientContext = (V **)vmView->clientContext;
    s32 handle, b;
    s32 selector;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeWaitEffectSequenceArgumentFormat, &handle, &b);
    switch (b) {
    case 1: selector = 1; break;
    case 2: selector = 2; break;
    default: selector = 3; break;
    }
    goto c;
bd:
    (*clientContext)->yield(1);
c:
    if (Efx_IsHandleSequenceActive(handle, selector) != 0) goto bd;
    return 2;
}
