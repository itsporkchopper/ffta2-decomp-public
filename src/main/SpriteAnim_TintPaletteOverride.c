#include "sprite_resource.h"

extern u32 SpriteAnim_GetPaletteData(void *manager, SpriteAnimation *animation, u32 *paletteDataOut);
extern void Palette_AddTint(void *destination, u32 sourceAddress, u32 tintColor, u32 tintStrength, u32 colorCount);
extern void SpriteAnim_InvalidatePaletteUploads(SpriteAnimation *animation);

void SpriteAnim_TintPaletteOverride(void *manager, SpriteAnimation *animation, u32 tintColor, u32 tintStrength)
{
    u32 paletteDataAddress;
    void *paletteOverrideBuffer;
    u32 colorCount = SpriteAnim_GetPaletteData(manager, animation, &paletteDataAddress) >> 1;
    if (colorCount == 0 || (paletteOverrideBuffer = (void *)animation->paletteOverride) == 0) {
        return;
    }
    Palette_AddTint(paletteOverrideBuffer, paletteDataAddress, tintColor, tintStrength, colorCount);
    SpriteAnim_InvalidatePaletteUploads(animation);
}
