#include "types.h"
typedef struct { u16 id; u16 p; u32 sz; void *buf; } E12;
extern E12 gMenuGraphicsBufferCopyCacheEntries[];
extern void ResourceHeap_Free(u32 a, void *p);
#pragma opt_strength_reduction off
void MenuGraphics_ReleaseCachedResourceCopies(void)
{
    s32 i = 0;
    goto cond;
body:
    {
        E12 *e = &gMenuGraphicsBufferCopyCacheEntries[i];
        e->id = 0;
        e->sz = 0;
        if (e->buf != 0) {
            ResourceHeap_Free(4, e->buf);
            e->buf = 0;
        }
    }
    i++;
cond:
    if (i < 12) goto body;
}
