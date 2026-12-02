#include "types.h"

extern s32 Unit_ResolveSelector(s32);
extern void EventScript_SetUnitTilePositionAndSyncActor(s32, s32, s32);
extern s32 EventScript_QueueUnitTurn(s32, s32);

s32 EventScript_SetUnitTilePositionAndTurn(s32 unitSelector, s32 x, s32 y, s32 direction)
{
    s32 unit = Unit_ResolveSelector(unitSelector);
    if (unit == 0) {
        return 0;
    }
    EventScript_SetUnitTilePositionAndSyncActor(unit, x, y);
    return EventScript_QueueUnitTurn(unit, direction);
}
