#include "types.h"

extern u32 SpriteAnim_GetPaletteData(void *manager, u8 *animation, u32 *paletteDataOut);
extern void MI_CpuCopy8(u32 source, u32 destination, u32 byteCount);
extern void SpriteAnim_InvalidatePaletteUploads(u8 *animation);

void SpriteAnim_SetPaletteOverrideBuffer(void *manager, u8 *animation, u32 paletteOverrideBuffer, s32 copyPaletteData)
{
    u32 paletteData;
    *(u32 *)(animation + 0x14c) = paletteOverrideBuffer;
    if (copyPaletteData != 0) {
        u32 paletteByteCount = SpriteAnim_GetPaletteData(manager, animation, &paletteData);
        MI_CpuCopy8(paletteData, paletteOverrideBuffer, paletteByteCount);
    } else if (*(u32 *)(animation + 0x50) != 0) {
        SpriteAnim_GetPaletteData(manager, animation, &paletteData);
        *(u32 *)(animation + 0x50) = paletteData;
    }
    SpriteAnim_InvalidatePaletteUploads(animation);
}
