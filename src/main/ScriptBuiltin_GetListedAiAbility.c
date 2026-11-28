#include "types.h"
extern u8 gScriptBuiltinGetListedAiAbilityArgumentFormat[];
extern u8 *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(u8 *o, u8 *fmt, u32 *p);
extern u32 Battle_GetListedAiAbility(u8 *g, u32 a);
s32 ScriptBuiltin_GetListedAiAbility(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    u32 x;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetListedAiAbilityArgumentFormat, &x);
    *(u32 *)(vmView + 0x208) = Battle_GetListedAiAbility(gBattleCurrentUnitAiRuntime, x);
    return 2;
}
