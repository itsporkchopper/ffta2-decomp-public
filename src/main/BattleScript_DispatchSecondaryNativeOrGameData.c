#include "types.h"

extern const char gBattleScriptSecondaryNativeDispatchEntries[];
extern s32 ScriptVm_DispatchNativeFunction(s32 a, s32 b, const char *c, s32 d);
extern s32 ScriptBuiltin_DispatchGameDataOperations(s32 a, s32 b);

s32 BattleScript_DispatchSecondaryNativeOrGameData(s32 a, s32 b)
{
    if (ScriptVm_DispatchNativeFunction(a, b, gBattleScriptSecondaryNativeDispatchEntries, 5) >= 0) return;
    ScriptBuiltin_DispatchGameDataOperations(a, b);
}
