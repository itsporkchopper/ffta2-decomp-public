#include "types.h"
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 Unit_HasItemClassPermissionOverride(u32 o);
static inline BOOL has(u32 unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
BOOL UnitList_IsItemClassPermissionOverrideUnitEligible(u32 unit) {
    s32 a;
    s32 b;
    if (has(unit, 4)) goto yes;
    a = 0;
    b = 0;
    if (!has(unit, 1)) {
        if (!has(unit, 4)) b = 1;
    }
    if (b != 0) {
        if (!has(unit, 0x20)) a = 1;
    }
    if (a == 0) goto no;
yes:
    if (Unit_HasItemClassPermissionOverride(unit) != 0) return 1;
no:
    return 0;
}
