#include "efx_pool_entries.h"

extern u16 gEfxPoolResourceHeapOverrideIds[];
extern u32 EfxPool_BeginResourceLoad(EfxPoolEntry *);
extern void ResourceHeap_EnsureAllocatedRegion(void);

u32 EfxPool_CreateLoadRequest(u32 resourceKind, u16 resourceId, u32 sequenceResourceIndex)
{
    EfxPoolEntry *entry;
    EfxPoolEntry *nextFreeEntry;
    s32 heapOverrideResourceIndex;
    u32 v;

    entry = gEfxPoolEntryAndLoadStatePrefix.freeHead;
    if (entry != 0) {
        nextFreeEntry = entry->next;
        gEfxPoolEntryAndLoadStatePrefix.freeHead = nextFreeEntry;
        if (nextFreeEntry != 0) {
            nextFreeEntry->prev = 0;
        }
        entry->prev = gEfxPoolEntryAndLoadStatePrefix.activeTail;
        if (gEfxPoolEntryAndLoadStatePrefix.activeTail != 0) {
            gEfxPoolEntryAndLoadStatePrefix.activeTail->next = entry;
        } else {
            gEfxPoolEntryAndLoadStatePrefix.activeHead = entry;
        }
        gEfxPoolEntryAndLoadStatePrefix.activeTail = entry;
        entry->next = 0;
        v = gEfxPoolEntryAndLoadStatePrefix.handleGenerationCounter + 1;
        gEfxPoolEntryAndLoadStatePrefix.handleGenerationCounter = v;
        entry->handle.bits.generation = v;
        entry->resourceId = resourceId;
        entry->resourceGroup = 0;
        entry->state = 0;
        if (sequenceResourceIndex == 0xff) {
            sequenceResourceIndex = 1;
        }
        entry->sequenceResourceIndex = sequenceResourceIndex;
        entry->resourceKind = resourceKind;
        heapOverrideResourceIndex = 0;
        goto cond;
    body:
        if (resourceId == v) {
            entry->resourceKind = 5;
            ResourceHeap_EnsureAllocatedRegion();
        }
        heapOverrideResourceIndex++;
    cond:
        v = gEfxPoolResourceHeapOverrideIds[heapOverrideResourceIndex];
        if (v != 0) goto body;
        if (EfxPool_BeginResourceLoad(entry) == 0) {
            entry->state = 0;
        } else {
            return entry->handle.value;
        }
    }
    return 0;
}
