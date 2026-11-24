#include "types.h"
extern u8 *UnitRoster_GetArray(void);
extern BOOL Unit_HasLearnedAbility(u8 *o, s32 id);
BOOL UnitRoster_HasLearnedAbility(s32 id) {
    u8 *unit = UnitRoster_GetArray();
    s32 i = 0;
    goto cond;
body:
    if (Unit_HasLearnedAbility(unit, id) != 0) return 1;
    i++;
    unit += 0x11c;
cond:
    if (i < 0x18) goto body;
    return 0;
}
