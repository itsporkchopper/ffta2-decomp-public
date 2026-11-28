#include "types.h"
extern u32 UnitActor_GetUnit(u32);
extern u32 Unit_TestStateFlagOne(u32);
extern u32 Unit_TestFlagSafe(u32, u32);
extern void Unit_SetFlag(u32, u32, u32);
extern void UnitActor_QueueStateAnimationTransition(u32, u32, u32, u32);
void UnitActor_QueueStateAnimationWithFlagsCleared(u32 a, u32 b, u32 c)
{
    u32 r5, r4;
    r5 = Unit_TestStateFlagOne(UnitActor_GetUnit(b));
    r4 = Unit_TestFlagSafe(UnitActor_GetUnit(b), 2);
    Unit_SetFlag(UnitActor_GetUnit(b), 1, 0);
    Unit_SetFlag(UnitActor_GetUnit(b), 2, 0);
    UnitActor_QueueStateAnimationTransition(a, b, c, 0);
    Unit_SetFlag(UnitActor_GetUnit(b), 1, r5);
    Unit_SetFlag(UnitActor_GetUnit(b), 2, r4);
}
