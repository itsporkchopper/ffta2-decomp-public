#include "types.h"
extern u32 Unit_GetProperty(u32 o, u32 m);
extern u32 Unit_TestFlagSafe(u32 o, u32 k);
static inline BOOL has(u32 o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
BOOL UnitList_IsModeTwoUnitEligible(u32 o) {
    s32 a = 0;
    s32 b = 0;
    if (!has(o, 1)) {
        if (!has(o, 4)) b = 1;
    }
    if (b != 0) {
        if (!has(o, 0x20)) a = 1;
    }
    if (a != 0) {
        if (Unit_TestFlagSafe(o, 1) != 0) return 1;
    }
    return 0;
}
