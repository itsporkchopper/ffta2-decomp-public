#include "types.h"
extern void SpriteFrame_AllocTextureForResource(void *a, void *b);
void SpriteFrame_AllocateTextureStorage(void *a, void *b)
{
    SpriteFrame_AllocTextureForResource(a, b);
}
