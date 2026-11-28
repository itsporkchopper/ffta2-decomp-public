#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinQueryAiGridCellArgumentFormat[];
extern S *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_QueryAiGridCell(void *, s32, s32, s32);
s32 ScriptBuiltin_QueryAiGridCell(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b, c;
    s32 d;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinQueryAiGridCellArgumentFormat, &a, &b, &c);
    vmView->f208 = Battle_QueryAiGridCell(gBattleCurrentUnitAiRuntime, a, (u8)b, (u8)c);
    return 2;
}
