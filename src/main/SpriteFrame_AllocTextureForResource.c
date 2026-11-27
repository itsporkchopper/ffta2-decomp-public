#include "types.h"
extern u32 TextureHeap_Alloc(u32 v);
void SpriteFrame_AllocTextureForResource(u16 *a, u32 *out)
{
    *out = TextureHeap_Alloc(a[1] << 4);
}
