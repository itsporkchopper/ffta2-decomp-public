#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetEfxOamSpriteDrawingSuppressedArgumentFormatStorage[];
extern void EfxElement_SetOamSpriteDrawingSuppressed(s32);
s32 BattleScriptNative_SetEfxOamSpriteDrawingSuppressed(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetEfxOamSpriteDrawingSuppressedArgumentFormatStorage, &a);
    EfxElement_SetOamSpriteDrawingSuppressed(a);
    return 2;
}
