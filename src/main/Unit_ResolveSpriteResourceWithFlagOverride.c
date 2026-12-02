#include "types.h"
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 Unit_GetFlagSpriteResourceOverride(u32 v);
extern u32 Unit_GetDataProperty(u32 unit, s32 k);
static inline BOOL has(u32 o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
u32 Unit_ResolveSpriteResourceWithFlagOverride(u32 o)
{
    s32 r;
    if (!has(o, 0x20)) {
        r = Unit_GetFlagSpriteResourceOverride(Unit_GetProperty(o, 0x27));
        if (r != 0) return r;
    }
    if (has(o, 1)) return (u16)Unit_GetDataProperty(o, 0x56);
    return (u16)Unit_GetDataProperty(o, 0x54);
}
