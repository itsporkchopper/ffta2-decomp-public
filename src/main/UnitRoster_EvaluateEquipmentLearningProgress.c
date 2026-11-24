#include "types.h"
extern u8 *UnitRoster_GetArray(void);
extern u32 Unit_EvaluateEquipmentLearningProgress(u8 *o, s32 a, s32 b);
#pragma opt_strength_reduction off
BOOL UnitRoster_EvaluateEquipmentLearningProgress(s32 progressIncrement, s32 testOnly) {
    u8 *unit;
    s32 i;
    s32 r;
    unit = UnitRoster_GetArray();
    r = 0;
    i = 0;
    goto cond;
body:
    if (Unit_EvaluateEquipmentLearningProgress(unit, progressIncrement, testOnly) != 0) r = 1;
    i++;
    unit += 0x11c;
cond:
    if (i < 0x18) goto body;
    return r;
}
