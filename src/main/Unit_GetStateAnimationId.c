#include "types.h"
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 Unit_GetFirstFlagAnimationId(s32 v, s32 *out);
static inline BOOL has(u32 o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
s32 Unit_GetStateAnimationId(u32 o)
{
    s32 r;
    s32 t;
    if (has(o, 0x20)) return 1;
    r = Unit_GetFirstFlagAnimationId(Unit_GetProperty(o, 0x27), &t);
    if (t == 2) {
        if (has(o, 0x400)) return 4;
    }
    return r;
}
