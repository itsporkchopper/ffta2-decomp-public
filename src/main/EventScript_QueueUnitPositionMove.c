#include "types.h"

extern s32 Unit_ResolveSelector(s32);
extern void UnitActor_GetWorldPositionByUnit(s32, s16 *, s16 *, s16 *);
extern s32 FX_Sqrt(s32);
extern s32 Unit_GetDirection(s32);
extern void UnitActor_QueueAnimationByUnit(s32, s32, s32, s32, s32);
extern void UnitActor_QueuePositionMoveByUnit(s32, s32, s32, s32, s32);

s32 EventScript_QueueUnitPositionMove(s32 selector, s32 durationFromDistance, s32 useTileCoordinates, s32 n, s16 y0, s16 d, s32 last)
{
    s32 unit;
    s16 currentWorldX, currentWorldHeight, currentWorldZ;
    s16 destinationX, destinationZ, duration;
    unit = Unit_ResolveSelector(selector);
    if (unit == 0) {
        return 0;
    }
    UnitActor_GetWorldPositionByUnit(unit, &currentWorldX, &currentWorldHeight, &currentWorldZ);
    if (useTileCoordinates != 0) {
        destinationX = n * 32 + 16;
        destinationZ = y0 * 32 + 16;
    } else {
        destinationX = currentWorldX + n;
        destinationZ = currentWorldZ + y0;
    }
    if (durationFromDistance == 0) {
        duration = d;
    } else {
        s32 q = (destinationX - currentWorldX) * (destinationX - currentWorldX);
        q += (destinationZ - currentWorldZ) * (destinationZ - currentWorldZ);
        q = FX_Sqrt(q << 12);
        duration = (q / 4096) / d;
    }
    UnitActor_QueueAnimationByUnit(unit, 1, Unit_GetDirection(unit), 2, 0);
    UnitActor_QueuePositionMoveByUnit(unit, destinationX, destinationZ, duration, last);
    return unit;
}
