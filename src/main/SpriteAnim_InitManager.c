#include "sprite_resource.h"
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 RangePool_Create(s32 rangeStart, s32 rangeEnd, s32 entryCount, u32 allocatorAddress);
extern void TextureHeap_AllocPreferExactFit(void);
extern void PaletteHeap_AllocPreferExactFit(void);
extern void TextureHeap_Free(void);
extern void PaletteHeap_Free(void);
void SpriteAnim_InitManager(SpriteAnimManager *manager, SpriteResourceCache *cache)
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
