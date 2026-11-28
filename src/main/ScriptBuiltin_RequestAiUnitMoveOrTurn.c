#include "types.h"
extern u8 gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat[];
extern u8 *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(u32 a, u8 *fmt, u32 *p, u32 *q);
extern u32 Battle_RequestAiUnitMoveOrTurn(u8 *g, u32 a, u32 b);
s32 ScriptBuiltin_RequestAiUnitMoveOrTurn(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    u32 x, y;
    ScriptVm_ReadArguments((u32)vmView, gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat, &x, &y);
    *(u32 *)(vmView + 0x208) = Battle_RequestAiUnitMoveOrTurn(gBattleCurrentUnitAiRuntime, (u8)x, (u8)y);
    return 2;
}
