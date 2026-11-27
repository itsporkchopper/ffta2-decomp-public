#include "types.h"

typedef struct EfxPoolLoadRequestEntryView {
    u32 slotIndex : 6;
    u32 handleGeneration : 22;
    u32 handleType : 4;
    u32 resourceGroup;
    u32 pad8[3];
    u16 resourceId;
    u8 state : 4;
    u8 hi16 : 4;
    u8 pad17;
    struct EfxPoolLoadRequestEntryView *next;
    struct EfxPoolLoadRequestEntryView *prev;
    u8 sequenceResourceIndex;
    u8 pad21[3];
    u32 resourceKind;
} EfxPoolLoadRequestEntryView;

typedef struct {
    EfxPoolLoadRequestEntryView entries[16];
    EfxPoolLoadRequestEntryView *activeHead;
    EfxPoolLoadRequestEntryView *activeTail;
    EfxPoolLoadRequestEntryView *freeHead;
    u32 handleGenerationCounter;
    u8 resourceLoadActive;
    u8 b291;
} EfxPoolLoadRequestStateView;

extern EfxPoolLoadRequestStateView gEfxPoolEntryAndLoadStatePrefix;
extern u16 gEfxPoolResourceHeapOverrideIds[];
extern s32 EfxPool_BeginResourceLoad(EfxPoolLoadRequestEntryView *);
extern void ResourceHeap_EnsureAllocatedRegion(void);

u32 EfxPool_CreateLoadRequest(u32 resourceKind, u16 resourceId, u32 sequenceResourceIndex)
{
    EfxPoolLoadRequestEntryView *entry;
    EfxPoolLoadRequestEntryView *nextFreeEntry;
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
        entry->handleGeneration = v;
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
            return *(u32 *)entry;
        }
    }
    return 0;
}
