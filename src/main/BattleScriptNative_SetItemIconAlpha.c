#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetItemIconAlphaArgumentFormat[];
typedef struct { u8 pad[0x28]; u8 b28; } T;
s32 BattleScriptNative_SetItemIconAlpha(void *s, u32 functionId)
{
    s32 a;
    T *t;
    ScriptVm_ReadArguments(s, gBattleScriptNativeSetItemIconAlphaArgumentFormat, &t, &a);
    t->b28 = a;
    return 2;
}
