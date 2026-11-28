#include "types.h"
extern const char gScriptBuiltinApplyUnitActorDirectionAndPlacementArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot(s32 a);
s32 ScriptBuiltin_ApplyUnitActorDirectionAndPlacement(void *self, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinApplyUnitActorDirectionAndPlacementArgumentFormat, &a);
    UnitActor_CopyDirectionAndPlacementToBattleSlot(a);
    return 2;
}
