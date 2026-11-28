#include "types.h"
extern u8 gScriptBuiltinQueueAiAbilityActionArgumentFormat[];
extern u8 *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(u32 a, u8 *fmt, u32 *p, u32 *q, u32 *r);
extern void Battle_QueueAiAbilityAction(u8 *g, u32 a, u32 b, u32 c);
s32 ScriptBuiltin_QueueAiAbilityAction(void *vmContext, u32 functionId)
{
    u32 vmView = (u32)vmContext;
    u32 y, z, x;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinQueueAiAbilityActionArgumentFormat, &x, &y, &z);
    Battle_QueueAiAbilityAction(gBattleCurrentUnitAiRuntime, (u16)x, (u8)y, (u8)z);
    return 2;
}
