#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetItemIconDepthOffsetArgumentFormat[];
typedef struct { u8 pad[0x26]; u16 h26; } T;
s32 BattleScriptNative_SetItemIconDepthOffset(void *s, u32 functionId)
{
    T *t;
    s32 a;
    ScriptVm_ReadArguments(s, gBattleScriptNativeSetItemIconDepthOffsetArgumentFormat, &t, &a);
    t->h26 = a;
    return 2;
}
