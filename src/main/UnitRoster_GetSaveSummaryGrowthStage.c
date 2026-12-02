#include "unit.h"
extern Unit *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
static inline BOOL z(Unit *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL one(Unit *unit) {
    return Unit_GetProperty(unit, 4) == 1;
}
#pragma opt_strength_reduction off
u32 UnitRoster_GetSaveSummaryGrowthStage(void) {
    Unit *rosterUnit = UnitRoster_GetArray();
    s32 i = 0;
    goto cond;
body:
    if (!z(rosterUnit) && one(rosterUnit)) return Unit_GetProperty(rosterUnit, 0xe) & 0xff;
    i++;
    rosterUnit++;
cond:
    if (i < 0x18) goto body;
    return 1;
}
