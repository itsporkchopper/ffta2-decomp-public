#include "types.h"
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern void MI_CpuCopy8(u32 a, void *b, s32 n);
extern void BitArray_Set(void *bitArray, s32 i, s32 b);
extern u32 Unit_GetFlagSpriteResourceOverride(u32 flagBitsAddress);
extern u16 Unit_GetDefaultSpriteResource(u32 unit);
static inline BOOL has(u32 unit, u32 mask) {
    return (Unit_GetProperty(unit, 8) & mask) != 0;
}
u32 Unit_ResolveSpriteResource(u32 unit, s32 overrideFlag11)
{
    u8 flagScratch[12];
    if (!has(unit, 0x20) && overrideFlag11 != 0) {
        u32 resourceId;
        MI_CpuCopy8(Unit_GetProperty(unit, 0x27), flagScratch, 0xc);
        BitArray_Set(flagScratch, 0xb, overrideFlag11);
        resourceId = Unit_GetFlagSpriteResourceOverride((u32)flagScratch);
        if (resourceId != 0) return resourceId;
    }
    return Unit_GetDefaultSpriteResource(unit);
}
