#include "types.h"
typedef struct { u16 id; u16 p; u32 sz; void *buf; } E12;
extern E12 gMenuGraphicsBufferCopyCacheEntries[];
extern void *ResourceHeap_Alloc(u32 a, u32 b);
extern void MI_CpuCopy8(void *s, void *d, u32 n);
#pragma opt_strength_reduction off
s32 MenuGraphics_StoreBufferCopyById(u16 id, u32 sz, void *src)
{
    s32 i = 0;
    goto cond;
body:
    {
        E12 *e = &gMenuGraphicsBufferCopyCacheEntries[i];
        if (e->id == 0) {
            e->id = id;
            e->sz = sz;
            e->buf = ResourceHeap_Alloc(4, sz);
            MI_CpuCopy8(src, e->buf, sz);
            return 1;
        }
    }
    i++;
cond:
    if (i < 12) goto body;
    return 0;
}
