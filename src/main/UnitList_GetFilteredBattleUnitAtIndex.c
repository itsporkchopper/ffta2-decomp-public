#include "types.h"
#include "battle_action.h"
u32 UnitList_GetFilteredBattleUnitAtIndex(UnitAiRuntime *listContext, s32 unitIndex)
{
    u32 unit = 0;
    if (listContext->filteredUnitCount > unitIndex) unit = listContext->filteredUnits[unitIndex];
    return unit;
}
