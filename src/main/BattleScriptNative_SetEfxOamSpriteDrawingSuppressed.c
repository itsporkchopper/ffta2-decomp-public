#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de40[];
extern void EfxElement_SetOamSpriteDrawingSuppressed(s32);
s32 BattleScriptNative_SetEfxOamSpriteDrawingSuppressed(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211de40, &a);
    EfxElement_SetOamSpriteDrawingSuppressed(a);
    return 2;
}
