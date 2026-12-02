#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_GetDirection();
extern void UnitActor_QueueAnimationByUnit();
extern u32 UnitActor_QueueTurnByUnit();
static inline BOOL z6(u32 unit) { return Unit_GetProperty(unit, 6) == 0; }
u32 EventScript_QueueUnitTurn(u32 unit, u32 direction)
{
    u32 succeeded = 1;
    if (direction >= 0x1f) return 0;
    if (!z6(unit)) {
        u32 currentDirection = Unit_GetDirection(unit);
        if (direction == currentDirection) return 0;
        UnitActor_QueueAnimationByUnit(unit, 0, currentDirection, 2, 0);
        succeeded = UnitActor_QueueTurnByUnit(unit, direction, 4);
    }
    if (succeeded == 0) unit = 0;
    return unit;
}
