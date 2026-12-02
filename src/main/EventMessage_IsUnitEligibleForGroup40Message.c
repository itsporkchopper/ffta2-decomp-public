#include "types.h"
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 Unit_GetDataProperty(u32 unit, u32 k);
static inline BOOL has(u32 unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
static inline BOOL zero6(u32 unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
BOOL EventMessage_IsUnitEligibleForGroup40Message(u32 unit)
{
    s32 a, b;
    if (zero6(unit)) return 0;
    a = 0;
    b = a;
    if (!(has(unit, 1) ? 1 : a)) {
        if (!has(unit, 4)) b = 1;
    }
    if (b) {
        if (!has(unit, 0x20)) a = 1;
    }
    if (!a) {
        if (has(unit, 1)) return 0;
    }
    if (has(unit, 4)) {
        if (Unit_GetProperty(unit, 4) >= 9) return 0;
        if (Unit_GetProperty(unit, 4) == 0) return 0;
    }
    return Unit_GetDataProperty(unit, 0xb5) != 0;
}
