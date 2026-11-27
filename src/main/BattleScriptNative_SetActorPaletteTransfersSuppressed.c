#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de24[];
extern void BattleEffect_SetActorPaletteTransfersSuppressed(s32);
s32 BattleScriptNative_SetActorPaletteTransfersSuppressed(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211de24, &a);
    BattleEffect_SetActorPaletteTransfersSuppressed(a);
    return 2;
}
