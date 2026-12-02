#include "unit.h"
extern Unit *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
static inline BOOL z(Unit *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(Unit *unit, u32 propertyMask) {
    return (Unit_GetProperty(unit, 8) & propertyMask) != 0;
}
void UnitRoster_ClearSelectionPreferenceMarks(void) {
    Unit *rosterUnit = UnitRoster_GetArray();
    s32 rosterIndex = 0;
    goto cond;
body:
    if (z(rosterUnit)) goto next;
    if (!has(rosterUnit, 0x200)) rosterUnit->flags &= ~0x2;
next:
    rosterIndex++;
    rosterUnit++;
cond:
    if (rosterIndex < 0x18) goto body;
}
