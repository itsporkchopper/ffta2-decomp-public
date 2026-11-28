#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeProjectWorldPositionAndDiscardArgumentFormatStorage[];
extern void Map_ProjectWorldPosition(s16 *, s16 *, s16 *, s32, s32, s32);
s32 BattleScriptNative_ProjectWorldPositionAndDiscard(void *vm, u32 functionId)
{
    s32 a, b, c;
    s16 x, y, z;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeProjectWorldPositionAndDiscardArgumentFormatStorage, &a, &b, &c);
    Map_ProjectWorldPosition(&x, &y, &z, (s16)a, (s16)b, (s16)c);
    return 2;
}
