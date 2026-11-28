#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeWaitEffectSequenceArgumentFormat[];
extern s32 Efx_IsHandleSequenceActive(s32, s32);
typedef struct V { u8 pad[0xc]; void (*f)(s32); } V;
s32 BattleScriptNative_WaitEffectSequence(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    V **t = *(V ***)(vmView + 0x2d0);
    s32 a, b;
    s32 k;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeWaitEffectSequenceArgumentFormat, &a, &b);
    switch (b) {
    case 1: k = 1; break;
    case 2: k = 2; break;
    default: k = 3; break;
    }
    goto c;
bd:
    (*t)->f(1);
c:
    if (Efx_IsHandleSequenceActive(a, k) != 0) goto bd;
    return 2;
}
