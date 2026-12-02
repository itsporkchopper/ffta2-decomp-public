#include "unit.h"
extern Unit *UnitRoster_GetArray(void);
extern BOOL Unit_HasLearnedAbility(Unit *unit, s32 abilityId);
BOOL UnitRoster_HasLearnedAbility(s32 abilityId) {
    Unit *unit = UnitRoster_GetArray();
    s32 i = 0;
    goto cond;
body:
    if (Unit_HasLearnedAbility(unit, abilityId) != 0) return 1;
    i++;
    unit++;
cond:
    if (i < 0x18) goto body;
    return 0;
}
