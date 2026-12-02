#include "types.h"
#include "script_vm.h"
#include "battle_action.h"
extern const char gScriptBuiltinSetAiWorkingUnitArgumentFormat[];
extern u8 Unit_GetBattleSlotProperty(s32, s32);
s32 ScriptBuiltin_SetAiWorkingUnit(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gScriptBuiltinSetAiWorkingUnitArgumentFormat, &a);
    gBattleCurrentUnitAiRuntime[0]->actingUnit = a;
    gBattleCurrentUnitAiRuntime[0]->sourceTileX = Unit_GetBattleSlotProperty(a, 0x2e);
    gBattleCurrentUnitAiRuntime[0]->sourceTileY = Unit_GetBattleSlotProperty(a, 0x2f);
    return 2;
}
