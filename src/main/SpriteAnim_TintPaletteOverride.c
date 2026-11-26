#include "types.h"

extern u32 SpriteAnim_GetPaletteData(void *a, u8 *b, u32 *out);
extern void Palette_AddTint(void *a, u32 out, u32 c, u32 d, u32 n);
extern void SpriteAnim_InvalidatePaletteUploads(u8 *b);

void SpriteAnim_TintPaletteOverride(void *a, u8 *b, u32 c, u32 d)
{
    u32 out;
    void *q;
    u32 n = SpriteAnim_GetPaletteData(a, b, &out) >> 1;
    if (n == 0 || (q = *(void **)(b + 0x14c)) == 0) {
        return;
    }
    Palette_AddTint(q, out, c, d, n);
    SpriteAnim_InvalidatePaletteUploads(b);
}
