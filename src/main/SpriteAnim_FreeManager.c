#include "sprite_resource.h"

extern void SpriteAnim_Release(SpriteAnimManager *manager, SpriteAnimation *animation);
extern void Mem_Free(void *allocation);
extern void PaletteHeap_FreeAll(void);
extern void TextureHeap_FreeAll(void);


u32 SpriteAnim_FreeManager(SpriteAnimManager *manager)
{
    u32 resourceCacheAddress = manager->resourceCache;
    SpriteAnimation *animation;
    goto c;
b:
    SpriteAnim_Release(manager, animation);
c:
    animation = manager->activeAnimations;
    if (animation != 0) goto b;
    if (manager->texturePool != 0) {
        Mem_Free((void *)manager->texturePool);
    }
    if (manager->palettePool != 0) {
        Mem_Free((void *)manager->palettePool);
    }
    manager->texturePool = 0;
    manager->palettePool = 0;
    if ((manager->managerFlags & 4) == 0) {
        PaletteHeap_FreeAll();
        TextureHeap_FreeAll();
    }
    return resourceCacheAddress;
}
