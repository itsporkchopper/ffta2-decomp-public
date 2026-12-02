#include "types.h"
#include "script_vm.h"
extern u8 gBattleCalcSpCalcEntryArgumentFormat[];
u32 BattleCalc_CallSpCalcEntry(ScriptVm *scriptVm, u32 argument)
{
    ScriptVm_PushArguments(scriptVm, gBattleCalcSpCalcEntryArgumentFormat, argument);
    return ScriptVm_CallFunction(scriptVm, 0, 1);
}
