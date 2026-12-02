#include "sprite_resource.h"

extern u32 SpriteAnim_GetPaletteData(void *manager, SpriteAnimation *animation, u32 *paletteDataOut);
extern void MI_CpuCopy8(u32 source, u32 destination, u32 byteCount);
extern void SpriteAnim_InvalidatePaletteUploads(SpriteAnimation *animation);

void SpriteAnim_SetPaletteOverrideBuffer(void *manager, SpriteAnimation *animation, u32 paletteOverrideBuffer, s32 copyPaletteData)
{
    u32 paletteData;
    animation->paletteOverride = paletteOverrideBuffer;
    if (copyPaletteData != 0) {
        u32 paletteByteCount = SpriteAnim_GetPaletteData(manager, animation, &paletteData);
        MI_CpuCopy8(paletteData, paletteOverrideBuffer, paletteByteCount);
    } else if (animation->layers[0].paletteSource != 0) {
        SpriteAnim_GetPaletteData(manager, animation, &paletteData);
        animation->layers[0].paletteSource = paletteData;
    }
    SpriteAnim_InvalidatePaletteUploads(animation);
}
