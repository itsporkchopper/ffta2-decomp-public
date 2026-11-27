#include "types.h"
extern void Palette_TintByGrayLevel(u16 *dst, u16 *src, u32 c, s32 t, u32 n);
void Palette_TintByGrayLevelToRgb20G10B31(u16 *dst, u16 *src, s32 t, u32 n)
{
    Palette_TintByGrayLevel(dst, src, 0x7d54, t, n);
}
