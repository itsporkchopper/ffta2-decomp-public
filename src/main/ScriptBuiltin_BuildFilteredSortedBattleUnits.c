#include "types.h"
extern u8 gScriptBuiltinBuildFilteredSortedBattleUnitsArgumentFormat[];
extern u8 *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(u8 *o, u8 *fmt, u32 *p, u32 *q);
extern u32 UnitList_BuildFilteredSortedBattleUnits(u8 *g, u32 a, u32 b);
s32 ScriptBuiltin_BuildFilteredSortedBattleUnits(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    u32 x, y;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinBuildFilteredSortedBattleUnitsArgumentFormat, &x, &y);
    *(u32 *)(vmView + 0x208) = UnitList_BuildFilteredSortedBattleUnits(gBattleCurrentUnitAiRuntime, x, y);
    return 2;
}
