#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptStartCurrentEffectSequenceArgumentFormat[];
extern void Efx_StartHandleSequence(void *, s32);
typedef struct { u8 pad[0x110]; void *f110; } BattleScriptContextAccess;
s32 BattleScriptNative_StartCurrentEffectSequence(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 sequenceArgument;
    BattleScriptContextAccess *context = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptStartCurrentEffectSequenceArgumentFormat, &sequenceArgument);
    Efx_StartHandleSequence(context->f110, sequenceArgument);
    return 2;
}
