#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinApplyUnitActorDirectionAndPlacementArgumentFormat[];
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot(s32 unit);
s32 ScriptBuiltin_ApplyUnitActorDirectionAndPlacement(void *self, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinApplyUnitActorDirectionAndPlacementArgumentFormat, &a);
    UnitActor_CopyDirectionAndPlacementToBattleSlot(a);
    return 2;
}
