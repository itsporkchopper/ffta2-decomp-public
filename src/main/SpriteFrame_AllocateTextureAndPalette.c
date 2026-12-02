#include "types.h"
extern u32 TextureHeap_Alloc(u32 sizeBytes);
extern u32 PaletteHeap_Alloc(u32 sizeBytes);
void SpriteFrame_AllocateTextureAndPalette(u16 *resource, u32 *textureAddressOut, u32 *paletteAddressOut)
{
    *textureAddressOut = TextureHeap_Alloc(resource[1] << 4);
    *paletteAddressOut = PaletteHeap_Alloc(resource[3] << 4);
}
