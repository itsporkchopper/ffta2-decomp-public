#include "types.h"
extern u8 gScriptBuiltinSortAiGridIndicesArgumentFormat[];
extern u8 *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(u8 *o, u8 *fmt, u32 *p, u32 *q);
extern u32 Array_SortGridIndicesByMode(u8 *g, u32 a, u32 b);
s32 ScriptBuiltin_SortAiGridIndices(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    u32 x, y;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSortAiGridIndicesArgumentFormat, &x, &y);
    *(u32 *)(vmView + 0x208) = Array_SortGridIndicesByMode(gBattleCurrentUnitAiRuntime, x, y);
    return 2;
}
