#include "sprite_resource.h"
typedef struct { u8 pad[8]; s32 referenceCount; } R;
typedef struct T { u8 pad0[8]; s32 referenceCount; u32 key; u8 pad1[8]; R *graphicsRecord; u8 pad2[0x44]; u32 animationEntry; } T;
typedef struct { u8 pad[0xc]; u32 graphicsId; } U;
extern T *List_FindByKey(void *node, u32 key);
extern T *List_Append(void *head, void *node);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
T *SpriteResource_RequestFrameGraphics(SpriteResourceCache *cache, u32 resourceId, u32 graphicsId, u32 animationEntry)
{
    T *existingEntry;
    T *pendingLoad;
    U *graphicsRecord;
    u32 resourceKey;
    existingEntry = List_FindByKey(cache->graphicsEntries, graphicsId | (resourceId << 16) | 0x80000000);
    if (existingEntry != 0) {
        existingEntry->referenceCount++;
        return 0;
    }
    resourceKey = resourceId | 0x80000000;
    existingEntry = List_FindByKey(cache->pendingLoads, resourceKey);
    if (existingEntry != 0) {
        existingEntry->graphicsRecord->referenceCount++;
        return existingEntry;
    }
    pendingLoad = cache->allocFallbackBuffer(0x78);
    MI_CpuFill8(pendingLoad, 0, 0x78);
    pendingLoad->key = resourceKey;
    ((u8 *)pendingLoad)[0x5f] = 2;
    graphicsRecord = cache->allocFallbackBuffer(0x18);
    MI_CpuFill8(graphicsRecord, 0, 0x18);
    graphicsRecord->graphicsId = graphicsId;
    pendingLoad->graphicsRecord = (R *)graphicsRecord;
    pendingLoad->animationEntry = animationEntry;
    cache->pendingLoads = List_Append(cache->pendingLoads, pendingLoad);
    return pendingLoad;
}
