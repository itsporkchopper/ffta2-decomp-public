#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptStartCurrentEffectSequenceArgumentFormat[];
extern void Efx_StartHandleSequence(void *, s32);
typedef struct { u8 pad[0x110]; void *f110; } BattleScriptContextAccess;
typedef struct { u8 pad[0x2d0]; BattleScriptContextAccess *context; } BattleScriptVmAccess;
s32 BattleScriptNative_StartCurrentEffectSequence(BattleScriptVmAccess *vm)
{
    s32 sequenceArgument;
    BattleScriptContextAccess *context = vm->context;
    ScriptVm_ReadArguments(vm, gBattleScriptStartCurrentEffectSequenceArgumentFormat, &sequenceArgument);
    Efx_StartHandleSequence(context->f110, sequenceArgument);
    return 2;
}
