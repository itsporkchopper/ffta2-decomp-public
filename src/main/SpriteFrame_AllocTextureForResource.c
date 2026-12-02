#include "types.h"
extern u32 TextureHeap_Alloc(u32 sizeBytes);
void SpriteFrame_AllocTextureForResource(u16 *resource, u32 *textureAddressOut)
{
    *textureAddressOut = TextureHeap_Alloc(resource[1] << 4);
}
