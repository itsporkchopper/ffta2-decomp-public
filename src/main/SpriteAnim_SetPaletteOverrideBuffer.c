#include "types.h"

extern u32 SpriteAnim_GetPaletteData(void *a, u8 *b, u32 *out);
extern void MI_CpuCopy8(u32 a, u32 b, u32 c);
extern void SpriteAnim_InvalidatePaletteUploads(u8 *b);

void SpriteAnim_SetPaletteOverrideBuffer(void *a, u8 *b, u32 c, s32 d)
{
    u32 out;
    *(u32 *)(b + 0x14c) = c;
    if (d != 0) {
        u32 r = SpriteAnim_GetPaletteData(a, b, &out);
        MI_CpuCopy8(out, c, r);
    } else if (*(u32 *)(b + 0x50) != 0) {
        SpriteAnim_GetPaletteData(a, b, &out);
        *(u32 *)(b + 0x50) = out;
    }
    SpriteAnim_InvalidatePaletteUploads(b);
}
