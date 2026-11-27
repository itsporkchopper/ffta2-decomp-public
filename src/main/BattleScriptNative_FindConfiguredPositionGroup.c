#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de9c[];
extern s32 Dir_FindConfiguredPositionGroup(u8 *);
s32 BattleScriptNative_FindConfiguredPositionGroup(u8 *s)
{
    s32 a, b;
    u8 v[2];
    ScriptVm_ReadArguments(s, data_0211de9c, &a, &b);
    v[0] = a;
    v[1] = b;
    *(s32 *)(s + 0x208) = Dir_FindConfiguredPositionGroup(v);
    return 2;
}
