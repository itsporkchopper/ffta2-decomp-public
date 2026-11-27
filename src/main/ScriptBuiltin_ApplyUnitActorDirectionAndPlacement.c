#include "types.h"
extern const char data_0211c528[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot(s32 a);
s32 ScriptBuiltin_ApplyUnitActorDirectionAndPlacement(void *self)
{
    s32 a;
    ScriptVm_ReadArguments(self, data_0211c528, &a);
    UnitActor_CopyDirectionAndPlacementToBattleSlot(a);
    return 2;
}
