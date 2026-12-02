#include "script_vm.h"
extern s32 Efx_IsHandleSequenceActive(s32, s32);
typedef struct T { u8 pad[0x110]; s32 f110; } T;
s32 BattleScriptNative_AreEffectSequencesInactive(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    T *t = (T *)vmView->clientContext;
    vmView->intResult = 0;
    if (Efx_IsHandleSequenceActive(t->f110, 1) != 0) return 2;
    if (Efx_IsHandleSequenceActive(t->f110, 2) != 0) return 2;
    if (Efx_IsHandleSequenceActive(t->f110, 3) != 0) return 2;
    if (Efx_IsHandleSequenceActive(t->f110, 4) != 0) return 2;
    if (Efx_IsHandleSequenceActive(t->f110, 5) != 0) return 2;
    if (Efx_IsHandleSequenceActive(t->f110, 6) != 0) return 2;
    vmView->intResult = 1;
    return 2;
}
