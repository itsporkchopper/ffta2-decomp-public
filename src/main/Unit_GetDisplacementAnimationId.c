#include "types.h"
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 Unit_TestFlag(u32 unit, s32 k);
extern s32 Unit_GetStateAnimationId(u32 o);
static inline BOOL has(u32 o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
s32 Unit_GetDisplacementAnimationId(u32 o)
{
    if (has(o, 0x20)) return 1;
    if (Unit_TestFlag(o, 9) != 0 || Unit_TestFlag(o, 0x18) != 0) {
        return Unit_GetStateAnimationId(o);
    }
    return 0x13;
}
