#include "types.h"
extern void Palette_TintByGrayLevel(u16 *dst, u16 *src, u32 c, s32 t, u32 n);
void func_020489fc(u16 *dst, u16 *src, s32 t, u32 n)
{
    Palette_TintByGrayLevel(dst, src, 0x7d54, t, n);
}
