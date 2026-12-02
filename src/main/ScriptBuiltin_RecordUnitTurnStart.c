#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinRecordUnitTurnStartArgumentFormat[];
extern void Unit_IncrementTurnStartCount(s32);
s32 ScriptBuiltin_RecordUnitTurnStart(void *vmContext, u32 functionId)
{
    ScriptVm *scriptVm = vmContext;
    s32 unit;
    ScriptVm_ReadArguments(scriptVm, gScriptBuiltinRecordUnitTurnStartArgumentFormat, &unit);
    Unit_IncrementTurnStartCount(unit);
    Battle_GetContext()->battleFlags &= ~8;
    Battle_GetContext()->tilesMovedThisTurn = 0;
    return 2;
}
