#include "types.h"
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 Unit_TestFlagSafe(u32 unit, u32 k);
static inline BOOL has(u32 o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
BOOL UnitList_IsNonKoUnitEligible(u32 o) {
    if (has(o, 0x100)) return 0;
    switch (Unit_TestFlagSafe(o, 1)) { default: return 0; case 0: return 1; }
}
