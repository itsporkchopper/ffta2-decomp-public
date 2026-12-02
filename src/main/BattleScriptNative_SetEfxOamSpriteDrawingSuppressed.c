#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptNativeSetEfxOamSpriteDrawingSuppressedArgumentFormatStorage[];
extern void EfxElement_SetOamSpriteDrawingSuppressed(s32);
s32 BattleScriptNative_SetEfxOamSpriteDrawingSuppressed(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetEfxOamSpriteDrawingSuppressedArgumentFormatStorage, &a);
    EfxElement_SetOamSpriteDrawingSuppressed(a);
    return 2;
}
