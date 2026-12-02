#include "sprite_resource.h"
typedef struct { u8 pad[0x10]; void *buffer; } E;
extern void Mem_Free(void *ptr);
extern E *List_Remove(E *head, E *node);
extern void SpriteResource_ReleaseAnimation(void *cache, s32 animationEntry);
extern void SpriteResource_FreeReadRequests(void *p);
void SpriteResource_FreeCache(SpriteResourceCache *cache)
{
    E *entry;
    s32 animationEntry;
    Mem_Free(cache->animationTable);
    for (;;) {
        entry = cache->graphicsEntries;
        if (entry == 0) break;
        cache->graphicsEntries = List_Remove(entry, entry);
        Mem_Free(entry->buffer);
    }
    goto c2;
b2:
    SpriteResource_ReleaseAnimation(cache, animationEntry);
c2:
    animationEntry = cache->animationEntries;
    if (animationEntry != 0) goto b2;
    SpriteResource_FreeReadRequests(cache->pendingLoads);
}
