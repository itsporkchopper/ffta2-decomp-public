#include "types.h"
extern u32 Unit_GetProperty(u32 o, u32 m);
extern void MI_CpuCopy8(u32 a, void *b, s32 n);
extern void BitArray_Set(void *p, s32 a, s32 b);
extern s32 Unit_GetFlagSpriteResourceOverride(void *p);
extern void Unit_GetDefaultSpriteResource(u32 o);
static inline BOOL has(u32 unit, u32 mask) {
    return (Unit_GetProperty(unit, 8) & mask) != 0;
}
void Unit_ResolveSpriteResource(u32 unit, s32 x)
{
    u8 flagScratch[12];
    if (!has(unit, 0x20) && x != 0) {
        MI_CpuCopy8(Unit_GetProperty(unit, 0x27), flagScratch, 0xc);
        BitArray_Set(flagScratch, 0xb, x);
        if (Unit_GetFlagSpriteResourceOverride(flagScratch) != 0) return;
    }
    Unit_GetDefaultSpriteResource(unit);
}
