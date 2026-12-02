#include "unit.h"
extern Unit *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
static inline BOOL z(Unit *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(Unit *unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
#pragma opt_strength_reduction off
s32 UnitRoster_CollectEligibleEntryAssignedUnits(u32 entryId, Unit **unitsOut, s32 max) {
    Unit *rosterUnit = UnitRoster_GetArray();
    s32 unitCount = 0;
    s32 i = 0;
    goto cond;
body:
    if (z(rosterUnit)) goto next;
    if (has(rosterUnit, 0x20)) goto next;
    if (entryId != (u16)Unit_GetProperty(rosterUnit, 0x12)) goto next;
    if (has(rosterUnit, 4)) goto next;
    if (has(rosterUnit, 1)) goto next;
    if (unitsOut != 0) unitsOut[unitCount] = rosterUnit;
    unitCount++;
    if (unitCount > max) {
        unitCount = max;
        goto end;
    }
next:
    i++;
    rosterUnit++;
cond:
    if (i < 0x18) goto body;
end:
    return unitCount;
}
