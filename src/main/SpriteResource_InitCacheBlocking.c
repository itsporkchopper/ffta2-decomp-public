#include "types.h"
extern void SpriteResource_InitCache(void *p, u32 a, u32 b, u32 c);
extern void SpriteResource_WaitForFileSlot(void *x);
extern void SpriteResource_StartAnimationTableRead(void *p, void *buf);
extern void SpriteResource_FinishAnimationTableRead(void *p, void *buf, void *x);
void SpriteResource_InitCacheBlocking(void *cache, void *task, u32 allocPrimaryBuffer, u32 allocFallbackBuffer, u32 allocReadBuffer)
{
    u32 readRequest[2];
    SpriteResource_InitCache(cache, allocPrimaryBuffer, allocFallbackBuffer, allocReadBuffer);
    SpriteResource_WaitForFileSlot(task);
    SpriteResource_StartAnimationTableRead(cache, readRequest);
    SpriteResource_FinishAnimationTableRead(cache, readRequest, task);
}
