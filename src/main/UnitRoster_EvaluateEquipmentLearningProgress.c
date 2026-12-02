#include "unit.h"
extern Unit *UnitRoster_GetArray(void);
extern u32 Unit_EvaluateEquipmentLearningProgress(Unit *unit, s32 progressIncrement, s32 testOnly);
#pragma opt_strength_reduction off
BOOL UnitRoster_EvaluateEquipmentLearningProgress(s32 progressIncrement, s32 testOnly) {
    Unit *unit;
    s32 i;
    s32 anyUnitCompleted;
    unit = UnitRoster_GetArray();
    anyUnitCompleted = 0;
    i = 0;
    goto cond;
body:
    if (Unit_EvaluateEquipmentLearningProgress(unit, progressIncrement, testOnly) != 0) anyUnitCompleted = 1;
    i++;
    unit++;
cond:
    if (i < 0x18) goto body;
    return anyUnitCompleted;
}
