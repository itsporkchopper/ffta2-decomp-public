#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptStartCurrentEffectSequenceArgumentFormat[];
extern void Efx_StartHandleSequence(void *, s32);
typedef struct { u8 pad[0x110]; void *f110; } BattleScriptContextAccess;
typedef struct { u8 pad[0x2d0]; BattleScriptContextAccess *context; } BattleScriptVmAccess;
s32 BattleScriptNative_StartCurrentEffectSequence(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vmView = vmContext;
    s32 sequenceArgument;
    BattleScriptContextAccess *context = vmView->context;
    ScriptVm_ReadArguments(vmView, gBattleScriptStartCurrentEffectSequenceArgumentFormat, &sequenceArgument);
    Efx_StartHandleSequence(context->f110, sequenceArgument);
    return 2;
}
