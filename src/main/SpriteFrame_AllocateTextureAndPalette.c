#include "types.h"
extern u32 TextureHeap_Alloc(u32 v);
extern u32 PaletteHeap_Alloc(u32 v);
void SpriteFrame_AllocateTextureAndPalette(u16 *a, u32 *p, u32 *q)
{
    *p = TextureHeap_Alloc(a[1] << 4);
    *q = PaletteHeap_Alloc(a[3] << 4);
}
