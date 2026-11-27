#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dd50[];
extern void Map_ProjectWorldPosition(s16 *, s16 *, s16 *, s32, s32, s32);
s32 BattleScriptNative_ProjectWorldPositionAndDiscard(void *s)
{
    s32 a, b, c;
    s16 x, y, z;
    ScriptVm_ReadArguments(s, data_0211dd50, &a, &b, &c);
    Map_ProjectWorldPosition(&x, &y, &z, (s16)a, (s16)b, (s16)c);
    return 2;
}
