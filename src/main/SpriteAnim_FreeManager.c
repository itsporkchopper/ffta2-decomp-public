#include "types.h"

extern void SpriteAnim_Release(void *manager, void *animation);
extern void Mem_Free(void *allocation);
extern void PaletteHeap_FreeAll(void);
extern void TextureHeap_FreeAll(void);

typedef struct {
    u8 pad[0x5fa0];
    u32 resourceCacheAddress;
    void *activeAnimations;
    u32 fa8;
    u32 texturePool;
    u32 palettePool;
} SpriteAnimManagerTeardownPrefixView;

u32 SpriteAnim_FreeManager(SpriteAnimManagerTeardownPrefixView *manager)
{
    u32 resourceCacheAddress = manager->resourceCacheAddress;
    void *animation;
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
    if ((manager->fa8 & 4) == 0) {
        PaletteHeap_FreeAll();
        TextureHeap_FreeAll();
    }
    return resourceCacheAddress;
}
