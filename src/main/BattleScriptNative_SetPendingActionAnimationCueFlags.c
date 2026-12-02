#include "script_vm.h"
extern const char gBattleScriptNativeSetPendingActionAnimationCueFlagsArgumentFormatStorage[];
typedef struct T { u8 pad[0x116]; u16 h116; } T;
s32 BattleScriptNative_SetPendingActionAnimationCueFlags(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    T *t = (T *)vmView->clientContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeSetPendingActionAnimationCueFlagsArgumentFormatStorage, &a);
    t->h116 = a;
    t->h116 |= 0x1000;
    return 2;
}
