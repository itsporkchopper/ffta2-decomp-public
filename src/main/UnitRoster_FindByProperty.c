#include "unit.h"
extern Unit *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
static inline BOOL z(Unit *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
#pragma opt_strength_reduction off
Unit *UnitRoster_FindByProperty(u32 propertySelector, u32 propertyValue) {
    Unit *rosterUnit = UnitRoster_GetArray();
    s32 i = 0;
    goto cond;
body:
    if (!z(rosterUnit) && propertyValue == Unit_GetProperty(rosterUnit, propertySelector)) return rosterUnit;
    i++;
    rosterUnit++;
cond:
    if (i < 0x18) goto body;
    return 0;
}
