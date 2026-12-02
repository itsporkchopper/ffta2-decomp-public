#include "resource_heap_storage.h"

typedef struct {
    u32 baseAddress;
    u32 remainingBytes;
} ResourceHeapArena;

typedef struct {
    u8 listLinks[8];
    u32 startAddress;
    u32 sizeBytes;
} ResourceHeapRegionEntry;

typedef struct {
    u32 sizeBytes;
    u8 remainingDescriptorBytes[0x10];
} ResourceHeapSizeAlias;

typedef struct {
    u32 backingBase;
    u32 currentBuffer;
    u32 capacityBytes;
} RenderScratchBufferState;

/* .bss is laid out in reverse definition order: arena, scratch buffer, pools. */
// linker-alias: gResourceHeapEntryPoolCounts gResourceHeapEntryPools 0x44 .bss
// linker-alias: gResourceHeaps gResourceHeapEntryPools 0x88 .bss
// linker-alias: gResourceHeapSizes gResourceHeapEntryPools 0x8c .bss
// linker-alias: gResourceHeapFreeLists gResourceHeapEntryPools 0x90 .bss
// linker-alias: gResourceHeapIds gResourceHeapEntryPools 0x98 .bss
// linker-alias: gResourceHeapExternalRegionFreeList gResourceHeapEntryPools 0xb8 .bss
// linker-alias: gResourceHeapExternalRegionUsedList gResourceHeapEntryPools 0xbc .bss
// linker-alias: gResourceHeapExternalRegionId gResourceHeapEntryPools 0xc0 .bss
// linker-alias: gResourceHeapAllocatedRegionBaseAndSize gResourceHeapEntryPools 0xc4 .bss
// linker-alias: gResourceHeapAllocatedRegionFreeList gResourceHeapEntryPools 0xcc .bss
// linker-alias: gResourceHeapAllocatedRegionUsedListAndId gResourceHeapEntryPools 0xd0 .bss
// linker-alias: gResourceHeap4BaseAndSize gResourceHeapEntryPools 0xd8 .bss
// linker-alias: gResourceHeap4FreeList gResourceHeapEntryPools 0xe0 .bss
// linker-alias: gResourceHeap4AllocatedRegionList gResourceHeapEntryPools 0xe4 .bss
// linker-alias: gResourceHeap4Id gResourceHeapEntryPools 0xe8 .bss
ResourceHeapStorage gResourceHeapEntryPools;
RenderScratchBufferState gRenderScratchBufferState;
ResourceHeapArena gResourceHeapArena;

extern u32 gResourceHeapEntryPoolCounts[];
extern ResourceHeapDescriptor gResourceHeaps[];
extern ResourceHeapSizeAlias gResourceHeapSizes[];
extern char gResourceHeapFreeLists[];
extern u32 gResourceHeapIds[];
extern char gResourceHeap4BaseAndSize[];
extern char gResourceHeap4FreeList[];
extern u8 gResourceHeapAllocatedRegionFreeList[];
extern u8 gResourceHeapAllocatedRegionUsedListAndId[];
extern u8 gResourceHeapExternalRegionFreeList[];
extern u8 gResourceHeapExternalRegionUsedList[];

u32 gResourceHeap4InitializationPending = 1;

extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern s32 Mem_AllocSigned(s32 heapId, s32 signedSize);
extern u32 Mem_AllocAbsoluteSizeFromHeapTail(s32 heapId, u32 sizeBytes);
extern void Mem_FreeThunk(u32 address);
extern s32 Heap_AllocHead(void *, u32, void *, s32);
extern s32 Heap_AllocTail(void *, u32, void *, s32);
extern s32 Heap_FreeAddress(void *, u32, void *, s32);
extern void Heap_ResetDescriptor(void *, void *);
extern void *Pool_AllocEntryThunk(void *pool, s32 poolIndex, s32 entrySizeBytes);
extern void DList_Append(void *, void *);
extern void DList_FreeAllToPool(void *, void *);
extern void RenderScratch_Init(void);
extern void RenderScratch_Shutdown(void);
extern void ResourceHeap_ResetById(u32 heapId);

u32 ResourceHeap_AllocArenaTail(u32 sizeBytes)
{
    if (sizeBytes > gResourceHeapArena.remainingBytes) return 0;
    gResourceHeapArena.remainingBytes -= sizeBytes;
    return gResourceHeapArena.baseAddress + gResourceHeapArena.remainingBytes;
}

void ResourceHeap_InitEntryPool(u32 entryCount)
{
    s32 poolIndex = 0;
    s32 z = 0;
    goto cond;
body:
    if (poolIndex != 3) {
        gResourceHeapEntryPools.entryPools[poolIndex] = z;
        gResourceHeapEntryPoolCounts[poolIndex] = z;
    }
    poolIndex++;
cond:
    if (poolIndex < 0x11) goto body;
    gResourceHeapEntryPools.entryPoolCounts[4] = entryCount;
    gResourceHeapEntryPools.entryPools[4] = ResourceHeap_AllocArenaTail((entryCount * 0x14 + 0x1f) & ~0x1f);
    MI_CpuFill8((void *)gResourceHeapEntryPools.entryPools[4], 0, gResourceHeapEntryPools.entryPoolCounts[4] * 0x14);
}

void ResourceHeap_ClearEntryPool(void)
{
    gResourceHeapEntryPools.entryPools[4] = 0;
    gResourceHeapEntryPools.entryPoolCounts[4] = 0;
}

#pragma opt_propagation off
#pragma opt_lifetimes off
void ResourceHeap_InitDefaultLayout(void)
{
    u8 i;
    ResourceHeapRegionEntry *freeRegion;
    gResourceHeapArena.remainingBytes = 0x29ee0;
    gResourceHeapArena.baseAddress = Mem_AllocSigned(4, 0x29ee0);
    ResourceHeap_InitEntryPool(0x258);
    if (gResourceHeap4InitializationPending != 0) {
        s16 entryCount = 0x80;
        u32 alignedPoolBytes = (entryCount * 0x14 + 0x1f) & ~0x1f;
        gResourceHeapEntryPools.entryPoolCounts[3] = entryCount;
        gResourceHeapEntryPools.entryPools[3] = Mem_AllocAbsoluteSizeFromHeapTail(3, alignedPoolBytes);
        MI_CpuFill8((void *)gResourceHeapEntryPools.entryPools[3], 0, alignedPoolBytes);
    }
    i = 0;
    goto cond1;
body1:
    if (i != 4) ResourceHeap_ResetById(i);
    i++;
cond1:
    if (i < 5) goto body1;
    gResourceHeaps[0].baseAddress = ResourceHeap_AllocArenaTail(0x18800);
    gResourceHeaps[0].sizeBytes = 0x18800;
    gResourceHeaps[1].baseAddress = ResourceHeap_AllocArenaTail(0xe800);
    gResourceHeaps[1].sizeBytes = 0xe800;
    if (gResourceHeap4InitializationPending != 0) {
        Heap_ResetDescriptor(gResourceHeap4BaseAndSize, &gResourceHeapEntryPools);
        gResourceHeaps[4].heapId = 4;
        gResourceHeaps[4].baseAddress = Mem_AllocAbsoluteSizeFromHeapTail(3, 0xb400);
        gResourceHeaps[4].sizeBytes = 0xb400;
        freeRegion = Pool_AllocEntryThunk(&gResourceHeapEntryPools, 3, 0x14);
        freeRegion->startAddress = gResourceHeaps[4].baseAddress;
        freeRegion->sizeBytes = gResourceHeaps[4].sizeBytes;
        DList_Append(freeRegion, gResourceHeap4FreeList);
        gResourceHeap4InitializationPending = 0;
    }
    i = 0;
    goto cond2;
body2:
    if (i != 2) {
        if (i != 3) {
            if (i != 4) {
                freeRegion = Pool_AllocEntryThunk(&gResourceHeapEntryPools, 4, 0x14);
                freeRegion->startAddress = gResourceHeaps[i].baseAddress;
                freeRegion->sizeBytes = gResourceHeapSizes[i].sizeBytes;
                DList_Append(freeRegion, &gResourceHeaps[i].freeRegions);
            }
        }
    }
    i++;
cond2:
    if (i < 5) goto body2;
    RenderScratch_Init();
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset

void ResourceHeap_InitCompactLayout(void)
{
    u8 heapId;
    ResourceHeapRegionEntry *freeRegion;
    gResourceHeapArena.remainingBytes = 0x10a00;
    gResourceHeapArena.baseAddress = Mem_AllocSigned(4, 0x10a00);
    ResourceHeap_InitEntryPool(0x80);
    heapId = 0;
    goto cond;
body:
    if (heapId != 4) ResourceHeap_ResetById(heapId);
    heapId++;
cond:
    if (heapId < 5) goto body;
    gResourceHeaps[0].baseAddress = ResourceHeap_AllocArenaTail(0x10000);
    gResourceHeaps[0].sizeBytes = 0x10000;
    freeRegion = Pool_AllocEntryThunk(&gResourceHeapEntryPools, 4, 0x14);
    freeRegion->startAddress = gResourceHeaps[0].baseAddress;
    freeRegion->sizeBytes = gResourceHeaps[0].sizeBytes;
    DList_Append(freeRegion, gResourceHeapFreeLists);
    RenderScratch_Init();
}

void ResourceHeap_Shutdown(void)
{
    u8 heapId = 0;
    goto cond;
body:
    if (heapId != 4) {
        ResourceHeapDescriptor *heap = &gResourceHeaps[heapId];
        DList_FreeAllToPool(&heap->freeRegions, &gResourceHeapEntryPools);
        DList_FreeAllToPool(&heap->allocatedRegions, &gResourceHeapEntryPools);
        gResourceHeaps[heapId].baseAddress = 0;
        gResourceHeapSizes[heapId].sizeBytes = 0;
    }
    heapId++;
cond:
    if (heapId < 5) goto body;
    ResourceHeap_ClearEntryPool();
    if (gResourceHeapArena.baseAddress != 0) {
        Mem_FreeThunk(gResourceHeapArena.baseAddress);
        gResourceHeapArena.baseAddress = 0;
    }
    RenderScratch_Shutdown();
}

void ResourceHeap_ResetById(u32 heapId)
{
    u32 descriptorOffset = heapId * 0x14;
    Heap_ResetDescriptor((u8 *)gResourceHeaps + descriptorOffset, &gResourceHeapEntryPools);
    *(u32 *)((u8 *)gResourceHeapIds + descriptorOffset) = heapId;
}

s32 ResourceHeap_Alloc(u32 heapId, u32 sizeBytes)
{
    s32 address;
    if (sizeBytes == 0) return 0;
    if (sizeBytes & 3) sizeBytes += 4 - (sizeBytes & 3);
    if (heapId == 4) {
        address = Heap_AllocHead(&gResourceHeaps[heapId], sizeBytes, &gResourceHeapEntryPools, 3);
    } else {
        address = Heap_AllocHead(&gResourceHeaps[heapId], sizeBytes, &gResourceHeapEntryPools, 4);
    }
    if (address == -1) address = 0;
    return address;
}

s32 ResourceHeap_AllocTail(u32 heapId, u32 sizeBytes)
{
    s32 address;
    if (sizeBytes == 0) return 0;
    if (sizeBytes & 3) sizeBytes += 4 - (sizeBytes & 3);
    if (heapId == 4) {
        address = Heap_AllocTail(&gResourceHeaps[heapId], sizeBytes, &gResourceHeapEntryPools, 3);
    } else {
        address = Heap_AllocTail(&gResourceHeaps[heapId], sizeBytes, &gResourceHeapEntryPools, 4);
    }
    if (address == -1) address = 0;
    return address;
}

s32 ResourceHeap_Free(u32 heapId, u32 address)
{
    if (heapId == 4) {
        return Heap_FreeAddress(&gResourceHeaps[heapId], address, &gResourceHeapEntryPools, 3);
    } else {
        return Heap_FreeAddress(&gResourceHeaps[heapId], address, &gResourceHeapEntryPools, 4);
    }
}

void ResourceHeap_InitExternalRegion(u32 baseAddress)
{
    ResourceHeapRegionEntry *freeRegion;
    gResourceHeaps[2].baseAddress = baseAddress;
    gResourceHeaps[2].sizeBytes = 0x8000;
    freeRegion = Pool_AllocEntryThunk(&gResourceHeapEntryPools, 4, 0x14);
    freeRegion->startAddress = gResourceHeaps[2].baseAddress;
    freeRegion->sizeBytes = gResourceHeaps[2].sizeBytes;
    DList_Append(freeRegion, gResourceHeapExternalRegionFreeList);
}

void ResourceHeap_ClearExternalRegion(void)
{
    DList_FreeAllToPool(gResourceHeapExternalRegionFreeList, &gResourceHeapEntryPools);
    DList_FreeAllToPool(gResourceHeapExternalRegionUsedList, &gResourceHeapEntryPools);
    gResourceHeaps[2].baseAddress = 0;
    gResourceHeaps[2].sizeBytes = 0;
}

void ResourceHeap_EnsureAllocatedRegion(void)
{
    ResourceHeapRegionEntry *freeRegion;
    if (gResourceHeaps[3].baseAddress != 0) return;
    gResourceHeaps[3].baseAddress = (u32)Mem_AllocSigned(5, 0x23000);
    gResourceHeaps[3].sizeBytes = 0x23000;
    freeRegion = Pool_AllocEntryThunk(&gResourceHeapEntryPools, 4, 0x14);
    freeRegion->startAddress = gResourceHeaps[3].baseAddress;
    freeRegion->sizeBytes = gResourceHeaps[3].sizeBytes;
    DList_Append(freeRegion, gResourceHeapAllocatedRegionFreeList);
}

void ResourceHeap_ReleaseAllocatedRegion(void)
{
    DList_FreeAllToPool(gResourceHeapAllocatedRegionFreeList, &gResourceHeapEntryPools);
    DList_FreeAllToPool(gResourceHeapAllocatedRegionUsedListAndId, &gResourceHeapEntryPools);
    if (gResourceHeaps[3].baseAddress == 0) return;
    Mem_FreeThunk(gResourceHeaps[3].baseAddress);
    gResourceHeaps[3].baseAddress = 0;
}

void RenderScratch_Init(void)
{
    u32 buffer;
    MI_CpuFill8(&gRenderScratchBufferState, 0, 0xc);
    gRenderScratchBufferState.capacityBytes = 0x2000;
    buffer = Mem_AllocSigned(3, 0x2000);
    gRenderScratchBufferState.backingBase = buffer;
    gRenderScratchBufferState.currentBuffer = buffer;
}

void RenderScratch_Shutdown(void)
{
    if (gRenderScratchBufferState.backingBase != 0) Mem_FreeThunk(gRenderScratchBufferState.backingBase);
    MI_CpuFill8(&gRenderScratchBufferState, 0, 0xc);
}

u32 RenderScratch_GetBuffer(u32 requiredBytes)
{
    if (requiredBytes > gRenderScratchBufferState.capacityBytes) return 0;
    return gRenderScratchBufferState.currentBuffer;
}
