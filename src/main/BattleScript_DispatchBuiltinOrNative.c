#include "types.h"
extern const char gBattleScriptBuiltinDispatchTable[];
extern s32 ScriptVm_DispatchNativeFunction(s32, s32, const char *, s32);
extern void BattleScript_DispatchNative(s32, s32);
void BattleScript_DispatchBuiltinOrNative(s32 a, s32 b)
{
    if (ScriptVm_DispatchNativeFunction(a, b, gBattleScriptBuiltinDispatchTable, 0x8a) < 0) {
        BattleScript_DispatchNative(a, b);
    }
}
