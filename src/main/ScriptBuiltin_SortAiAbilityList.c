#include "types.h"
extern u8 gScriptBuiltinSortAiAbilityListArgumentFormat[];
extern u8 *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(u32 o, u8 *fmt, u32 *p);
extern void Battle_SortAiAbilityListByMode(u8 *g, u32 a);
s32 ScriptBuiltin_SortAiAbilityList(void *vmContext, u32 functionId)
{
    u32 vmView = (u32)vmContext;
    u32 x;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSortAiAbilityListArgumentFormat, &x);
    Battle_SortAiAbilityListByMode(gBattleCurrentUnitAiRuntime, x);
    return 2;
}
