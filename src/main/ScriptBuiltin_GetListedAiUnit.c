#include "types.h"
extern u8 gScriptBuiltinGetListedAiUnitArgumentFormat[];
extern u8 *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(u8 *o, u8 *fmt, u32 *p);
extern u32 UnitList_GetFilteredBattleUnitAtIndex(u8 *g, u32 a);
s32 ScriptBuiltin_GetListedAiUnit(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    u32 x;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetListedAiUnitArgumentFormat, &x);
    *(u32 *)(vmView + 0x208) = UnitList_GetFilteredBattleUnitAtIndex(gBattleCurrentUnitAiRuntime, x);
    return 2;
}
