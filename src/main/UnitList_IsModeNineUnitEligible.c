#include "types.h"
extern u32 Unit_GetProperty(u32 o, u32 m);
extern u32 Unit_HasItemClassPermissionOverride(u32 o);
static inline BOOL has(u32 o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
BOOL UnitList_IsModeNineUnitEligible(u32 o) {
    s32 a;
    s32 b;
    if (has(o, 4)) goto yes;
    a = 0;
    b = 0;
    if (!has(o, 1)) {
        if (!has(o, 4)) b = 1;
    }
    if (b != 0) {
        if (!has(o, 0x20)) a = 1;
    }
    if (a == 0) goto no;
yes:
    if (Unit_HasItemClassPermissionOverride(o) != 0) return 1;
no:
    return 0;
}
