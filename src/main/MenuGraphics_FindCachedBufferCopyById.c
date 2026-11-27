#include "types.h"
typedef struct { u16 id; u16 p; u32 sz; void *buf; } E12;
extern E12 gMenuGraphicsBufferCopyCacheEntries[];
#pragma opt_strength_reduction off
#pragma opt_propagation off
E12 *MenuGraphics_FindCachedBufferCopyById(u32 id)
{
    s32 i = 0;
    goto cond;
body:
    if (id == gMenuGraphicsBufferCopyCacheEntries[i].id) return &gMenuGraphicsBufferCopyCacheEntries[i];
    i++;
cond:
    if (i < 12) goto body;
    return 0;
}
