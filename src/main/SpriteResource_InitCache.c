#include "types.h"
typedef struct {
    u8 pad[0x3dd8];
    u32 allocPrimaryBuffer; u32 allocFallbackBuffer; u32 allocReadBuffer; u32 cgArchiveIndex; u32 sstArchiveIndex;
} C;
extern struct { u32 a, b, c; } gSpriteResourceArchiveIndexLookupBase;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void SpriteResource_InitCache(C *cache, u32 allocPrimaryBuffer, u32 allocFallbackBuffer, u32 allocReadBuffer)
{
    MI_CpuFill8(cache, 0, 0x3dec);
    cache->allocPrimaryBuffer = allocPrimaryBuffer;
    cache->allocFallbackBuffer = allocFallbackBuffer;
    cache->allocReadBuffer = allocReadBuffer;
    cache->cgArchiveIndex = gSpriteResourceArchiveIndexLookupBase.b;
    cache->sstArchiveIndex = gSpriteResourceArchiveIndexLookupBase.c;
}
