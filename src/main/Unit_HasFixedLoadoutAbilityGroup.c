#include "types.h"
extern u32 Unit_GetProperty(u8 *unit, u32 propertyId);
extern u32 Unit_GetDataProperty(u8 *unit, u32 k);
static inline BOOL z(u8 *o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL has(u8 *o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
BOOL Unit_HasFixedLoadoutAbilityGroup(u8 *o) {
    if (z(o) || has(o, 0x20)) return 0;
    return Unit_GetDataProperty(o, 0x8e) != 0;
}
