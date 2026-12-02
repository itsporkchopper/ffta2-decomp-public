#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinBuildAiAbilityOriginTileListArgumentFormat[];
#include "battle_action.h"
extern s32 Battle_BuildAiAbilityOriginTileList(UnitAiRuntime *, s32, s32, s32, s32);
s32 ScriptBuiltin_BuildAiAbilityOriginTileList(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b, c, d;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinBuildAiAbilityOriginTileListArgumentFormat, &a, &b, &c, &d);
    vmView->intResult = Battle_BuildAiAbilityOriginTileList(gBattleCurrentUnitAiRuntime[0], (u16)a, (u8)b, (u8)c, d);
    return 2;
}
