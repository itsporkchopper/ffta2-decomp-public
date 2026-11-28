#include "types.h"
typedef struct { u8 pad[0x3dd8]; u32 allocPrimaryBuffer; } SpriteAnimCacheAllocatorPrefixView;
typedef struct {
    u8 pad[0x5fa0];
    SpriteAnimCacheAllocatorPrefixView *resourceCache; u8 pad1[8]; s32 texturePool; s32 palettePool; u8 pad2[4];
    void *allocTexture; void *allocPalette; void *freeTexture; void *freePalette;
} SpriteAnimManagerInitPrefixView;
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 RangePool_Create(s32 rangeStart, s32 rangeEnd, s32 entryCount, u32 allocatorAddress);
extern void TextureHeap_AllocPreferExactFit(void);
extern void PaletteHeap_AllocPreferExactFit(void);
extern void TextureHeap_Free(void);
extern void PaletteHeap_Free(void);
void SpriteAnim_InitManager(SpriteAnimManagerInitPrefixView *manager, SpriteAnimCacheAllocatorPrefixView *cache)
{
    MI_CpuFill8(manager, 0, 0x5fcc);
    manager->resourceCache = cache;
    manager->texturePool = RangePool_Create(0, 0x1000, 8, cache->allocPrimaryBuffer);
    manager->palettePool = RangePool_Create(0, 0x1000, 8, cache->allocPrimaryBuffer);
    manager->allocTexture = (void *)TextureHeap_AllocPreferExactFit;
    manager->allocPalette = (void *)PaletteHeap_AllocPreferExactFit;
    manager->freeTexture = (void *)TextureHeap_Free;
    manager->freePalette = (void *)PaletteHeap_Free;
}
