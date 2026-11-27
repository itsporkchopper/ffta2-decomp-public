#include "types.h"
extern void ScriptVm_PushArguments(u32 a, void *b, u32 c);
extern u32 ScriptVm_CallFunction(u32 a, u32 b, u32 c);
extern u8 gBattleCalcSpCalcEntryArgumentFormat[];
u32 BattleCalc_CallSpCalcEntry(u32 a, u32 b)
{
    ScriptVm_PushArguments(a, gBattleCalcSpCalcEntryArgumentFormat, b);
    return ScriptVm_CallFunction(a, 0, 1);
}
