#include "types.h"
extern u32 BattleCalc_LoadSpCalcScriptVm(u32 a);
extern u32 BattleCalc_CallSpCalcEntry(u32 a, u32 b);
extern void ScriptVm_Destroy(u32 a);
extern void Mem_Free(void);
u32 BattleCalc_RunSpCalcProgram(u32 a, u32 b)
{
    u32 h = BattleCalc_LoadSpCalcScriptVm(b);
    u32 r = BattleCalc_CallSpCalcEntry(h, a);
    ScriptVm_Destroy(h);
    Mem_Free();
    return r;
}
