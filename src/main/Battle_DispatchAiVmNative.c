#include "script_vm.h"

extern const ScriptVmNativeEntry gBattleAiVmNativeDispatchTable[];
#include "battle_action.h"
extern void Battle_PushAiTileListLevel(UnitAiRuntime *);
extern void Battle_PopAiTileListLevel(UnitAiRuntime *);
extern s32 Battle_GetDirectionTowardFilteredUnitOrRandom(UnitAiRuntime *);
extern s32 Battle_GetAiAbilityEvaluationFlags(UnitAiRuntime *);
extern s32 ScriptBuiltin_DispatchGameDataOperations(void *, u32);
s32 Battle_DispatchAiVmNative(ScriptVm *vm, u32 functionId)
{
    s32 status = ScriptVm_DispatchNativeFunction(vm, functionId, gBattleAiVmNativeDispatchTable, 0x2c);
    if (status >= 0) return status;
    switch (functionId) {
    case 5:
    case 6:
        return 2;
    case 0x545:
        Battle_PushAiTileListLevel(gBattleCurrentUnitAiRuntime[0]);
        return 2;
    case 0x546:
        Battle_PopAiTileListLevel(gBattleCurrentUnitAiRuntime[0]);
        return 2;
    case 0x571:
        vm->intResult = Battle_GetDirectionTowardFilteredUnitOrRandom(gBattleCurrentUnitAiRuntime[0]);
        return 2;
    case 0x563:
        vm->intResult = Battle_GetAiAbilityEvaluationFlags(gBattleCurrentUnitAiRuntime[0]);
        return 2;
    }
    return ScriptBuiltin_DispatchGameDataOperations(vm, functionId);
}
