#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetActorPaletteTransfersSuppressedArgumentFormatStorage[];
extern void BattleEffect_SetActorPaletteTransfersSuppressed(s32);
s32 BattleScriptNative_SetActorPaletteTransfersSuppressed(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetActorPaletteTransfersSuppressedArgumentFormatStorage, &a);
    BattleEffect_SetActorPaletteTransfersSuppressed(a);
    return 2;
}
