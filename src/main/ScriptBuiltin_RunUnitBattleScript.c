#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinRunUnitBattleScriptArgumentFormat[];
extern void BattleScript_StartRuntimeLoad(void *, s32);
extern s32 BattleScript_IsRuntimeTaskAbsent(void *);
extern s32 BattleScript_CallFunctionWithUnitArguments(void *, s32, s32);
extern void BattleScript_ReleaseRuntime(void *);
s32 ScriptBuiltin_RunUnitBattleScript(void *vmContext, u32 functionId)
{
    s32 unit;
    u8 battleScriptRuntime[16];
    s32 scriptCallResult;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinRunUnitBattleScriptArgumentFormat, &unit);
    BattleScript_StartRuntimeLoad(battleScriptRuntime, 0);
    goto c;
b:
    Battle_GetContext()->task->yield(1);
c:
    if (BattleScript_IsRuntimeTaskAbsent(battleScriptRuntime) == 0) goto b;
    scriptCallResult = BattleScript_CallFunctionWithUnitArguments(battleScriptRuntime, unit, Battle_GetContext()->tilesMovedThisTurn);
    BattleScript_ReleaseRuntime(battleScriptRuntime);
    if (scriptCallResult != 0) {
        Battle_GetContext()->battleFlags |= 8;
    }
    return 2;
}
