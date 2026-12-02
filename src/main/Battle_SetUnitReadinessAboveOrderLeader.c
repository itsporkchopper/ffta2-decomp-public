#include "battle_slot.h"

extern void Battle_BuildUnitOrderWithDefaultCost(s32 *orderedUnitsOut, s32 turnOffset, s32 outputCount, s32 applyToUnits);
extern s32 Unit_TestFlag(s32 unit, s32 flagIndex);
extern void Unit_SetFlag(s32 unit, s32 flagIndex, s32 flagValue);
extern u8 *Unit_GetProperty(s32 unit, s32 propertyId);

void Battle_SetUnitReadinessAboveOrderLeader(s32 unit)
{
    s32 orderedUnits[18];
    s32 leaderUnit, leaderReadiness;
    BattleSlot *battleSlot;
    Battle_BuildUnitOrderWithDefaultCost(orderedUnits, 0, 0x12, 0);
    leaderUnit = orderedUnits[0];
    if (Unit_TestFlag(leaderUnit, 4) != 0) {
        Unit_SetFlag(leaderUnit, 4, 0);
        Battle_BuildUnitOrderWithDefaultCost(orderedUnits, 0, 0x12, 0);
        leaderUnit = orderedUnits[0];
    }
    if (leaderUnit == unit) return;
    leaderReadiness = ((BattleSlot *)Unit_GetProperty(leaderUnit, 1))->readiness;
    battleSlot = (BattleSlot *)Unit_GetProperty(unit, 1);
    if (leaderReadiness > 100) battleSlot->readiness = leaderReadiness + 10;
    else battleSlot->readiness = 0x6e;
}
