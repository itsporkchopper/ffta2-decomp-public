#include "types.h"
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
static inline BOOL has(u32 unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
static inline BOOL zero6(u32 unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
BOOL EventMessage_IsUnitEligibleForGroup51Message(u32 unit)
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
    return a != 0;
}
