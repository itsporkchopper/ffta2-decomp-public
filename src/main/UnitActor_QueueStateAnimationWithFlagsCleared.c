#include "types.h"
extern u32 UnitActor_GetUnit(u32);
extern u32 Unit_TestKoStatus(u32);
extern u32 Unit_TestFlagSafe(u32, u32);
extern void Unit_SetFlag(u32, u32, u32);
extern void UnitActor_QueueStateAnimationTransition(u32, u32, u32, u32);
void UnitActor_QueueStateAnimationWithFlagsCleared(u32 manager, u32 actor, u32 pauseAtFirstFrame)
{
    u32 savedFlag1, savedFlag2;
    savedFlag1 = Unit_TestKoStatus(UnitActor_GetUnit(actor));
    savedFlag2 = Unit_TestFlagSafe(UnitActor_GetUnit(actor), 2);
    Unit_SetFlag(UnitActor_GetUnit(actor), 1, 0);
    Unit_SetFlag(UnitActor_GetUnit(actor), 2, 0);
    UnitActor_QueueStateAnimationTransition(manager, actor, pauseAtFirstFrame, 0);
    Unit_SetFlag(UnitActor_GetUnit(actor), 1, savedFlag1);
    Unit_SetFlag(UnitActor_GetUnit(actor), 2, savedFlag2);
}
