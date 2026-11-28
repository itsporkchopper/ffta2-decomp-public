#include "types.h"
extern u8 gScriptBuiltinGetSortedAiGridCoordinatesArgumentFormat[];
extern u8 *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(u8 *o, u8 *fmt, u32 *p, u32 *q, u32 **r);
extern u32 Array_GetSortedGridCoordinates(u8 *g, u32 a, u8 *b, u8 *c);
s32 ScriptBuiltin_GetSortedAiGridCoordinates(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    u32 *p, *q;
    u32 v;
    u8 b5, b4;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetSortedAiGridCoordinatesArgumentFormat, &v, (u32 *)&p, &q);
    *(u32 *)(vmView + 0x208) = Array_GetSortedGridCoordinates(gBattleCurrentUnitAiRuntime, v, &b5, &b4);
    *p = b5;
    *q = b4;
    return 2;
}
