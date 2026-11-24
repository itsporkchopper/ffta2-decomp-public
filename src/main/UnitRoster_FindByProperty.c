#include "types.h"
extern u8 *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(u8 *o, u32 m);
static inline BOOL z(u8 *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
#pragma opt_strength_reduction off
u8 *UnitRoster_FindByProperty(u32 propertySelector, u32 propertyValue) {
    u8 *rosterUnit = UnitRoster_GetArray();
    s32 i = 0;
    goto cond;
body:
    if (!z(rosterUnit) && propertyValue == Unit_GetProperty(rosterUnit, propertySelector)) return rosterUnit;
    i++;
    rosterUnit += 0x11c;
cond:
    if (i < 0x18) goto body;
    return 0;
}
