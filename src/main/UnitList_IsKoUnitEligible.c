#include "types.h"
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 Unit_TestFlagSafe(u32 unit, u32 k);
static inline BOOL has(u32 unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
BOOL UnitList_IsKoUnitEligible(u32 unit) {
    s32 a = 0;
    s32 b = 0;
    if (!has(unit, 1)) {
        if (!has(unit, 4)) b = 1;
    }
    if (b != 0) {
        if (!has(unit, 0x20)) a = 1;
    }
    if (a != 0) {
        if (Unit_TestFlagSafe(unit, 1) != 0) return 1;
    }
    return 0;
}
