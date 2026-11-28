#include "types.h"
extern u8 gScriptBuiltinBuildFilteredAiAbilityListArgumentFormat[];
extern u8 *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(u8 *o, u8 *fmt, u32 *p);
extern u32 Battle_BuildFilteredAiAbilityList(u8 *g, u32 a);
s32 ScriptBuiltin_BuildFilteredAiAbilityList(void *vmContext, u32 functionId)
{
    u8 *o = vmContext;
    u32 x;
    ScriptVm_ReadArguments(o, gScriptBuiltinBuildFilteredAiAbilityListArgumentFormat, &x);
    *(u32 *)(o + 0x208) = Battle_BuildFilteredAiAbilityList(gBattleCurrentUnitAiRuntime, x);
    return 2;
}
