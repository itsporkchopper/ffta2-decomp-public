#include "types.h"
extern void SpriteFrame_AllocTextureForResource(void *resource, void *out);
void SpriteFrame_AllocateTextureStorage(void *resource, void *textureAddressOut)
{
    SpriteFrame_AllocTextureForResource(resource, textureAddressOut);
}
