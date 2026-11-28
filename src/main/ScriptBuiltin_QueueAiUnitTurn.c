#include "types.h"
extern u8 gScriptBuiltinQueueAiUnitTurnArgumentFormat[];
extern u8 *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(u32 a, u8 *fmt, u32 *p);
extern void Battle_QueueAiUnitTurn(u8 *g, u32 a);
s32 ScriptBuiltin_QueueAiUnitTurn(void *vmContext, u32 functionId)
{
    u32 vmView = (u32)vmContext;
    u32 x;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinQueueAiUnitTurnArgumentFormat, &x);
    Battle_QueueAiUnitTurn(gBattleCurrentUnitAiRuntime, (u8)x);
    return 2;
}
