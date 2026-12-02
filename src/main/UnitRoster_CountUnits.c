#include "unit.h"
extern Unit *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
static inline BOOL z(Unit *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
#pragma opt_strength_reduction off
s32 UnitRoster_CountUnits(void) {
    Unit *unit;
    s32 i;
    s32 unitCount;
    unit = UnitRoster_GetArray();
    unitCount = 0;
    i = 0;
    goto cond;
body:
    if (!z(unit)) unitCount++;
    i++;
    unit++;
cond:
    if (i < 0x18) goto body;
    return unitCount;
}
