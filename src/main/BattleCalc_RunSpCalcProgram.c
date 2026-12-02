#include "types.h"
#include "script_vm.h"
extern ScriptVm *BattleCalc_LoadSpCalcScriptVm(u32 task);
extern u32 BattleCalc_CallSpCalcEntry(ScriptVm *scriptVm, u32 argument);
extern void Mem_Free(u32 ptr);
u32 BattleCalc_RunSpCalcProgram(u32 argument, u32 task)
{
    ScriptVm *scriptVm = BattleCalc_LoadSpCalcScriptVm(task);
    u32 result = BattleCalc_CallSpCalcEntry(scriptVm, argument);
    Mem_Free((u32)ScriptVm_Destroy(scriptVm));
    return result;
}
