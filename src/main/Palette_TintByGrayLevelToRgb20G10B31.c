#include "types.h"
extern void Palette_TintByGrayLevel(u16 *dst, u16 *src, u32 tint, s32 strength, u32 n);
void Palette_TintByGrayLevelToRgb20G10B31(u16 *dst, u16 *src, s32 strength, u32 n)
{
    Palette_TintByGrayLevel(dst, src, 0x7d54, strength, n);
}
