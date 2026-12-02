#ifndef RESOURCE_HEAP_STORAGE_H
#define RESOURCE_HEAP_STORAGE_H

#include "types.h"

typedef struct {
    u32 baseAddress;
    u32 sizeBytes;
    u32 freeRegions;
    u32 allocatedRegions;
    u32 heapId;
} ResourceHeapDescriptor;

typedef struct {
    u32 entryPools[17];
    u32 entryPoolCounts[17];
    ResourceHeapDescriptor heaps[5];
} ResourceHeapStorage;

extern ResourceHeapStorage gResourceHeapEntryPools;

#endif
