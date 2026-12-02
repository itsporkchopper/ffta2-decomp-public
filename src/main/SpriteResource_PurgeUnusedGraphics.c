#include "sprite_resource.h"
typedef struct N { struct N *next; u8 pad[4]; s32 referenceCount; u32 key; void *buffer; } N;
extern N *List_Remove(N *head, N *node);
extern void Mem_Free(void *ptr);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
static inline BOOL fl(u32 v)
{
    switch (v & 0x80000000) { default: return 1; case 0: return 0; }
}
void SpriteResource_PurgeUnusedGraphics(SpriteResourceCache *cache)
{
    N *entry = cache->graphicsEntries;
    N *n;
    goto cond;
body:
    n = entry->next;
    if (fl(entry->key) && entry->referenceCount <= 0) {
        cache->graphicsEntries = List_Remove(cache->graphicsEntries, entry);
        Mem_Free(entry->buffer);
        MI_CpuFill8(entry, 0, 0x18);
    }
    entry = n;
cond:
    if (entry != 0) goto body;
}
