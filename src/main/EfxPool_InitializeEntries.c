#include "types.h"

typedef struct EfxPoolInitializationEntryView {
    u32 slotIndex : 6;
    u32 handleGeneration : 22;
    u32 handleType : 4;
    u32 resourceGroupAddress;
    u32 pad[4];
    struct EfxPoolInitializationEntryView *next;
    struct EfxPoolInitializationEntryView *prev;
    u32 pad2[2];
} EfxPoolInitializationEntryView;

typedef struct {
    EfxPoolInitializationEntryView entries[16];
    EfxPoolInitializationEntryView *activeHead;
    EfxPoolInitializationEntryView *activeTail;
    EfxPoolInitializationEntryView *freeHead;
    u32 handleGenerationCounter;
    u8 resourceLoadActive;
    u8 b291;
} EfxPoolInitializationStateView;

extern EfxPoolInitializationStateView gEfxPoolEntryAndLoadStatePrefix;
extern void MI_CpuFill8(void *, u32, u32);
extern void Efx_ReleaseInstancesByType(u32);

#pragma opt_strength_reduction off
void EfxPool_InitializeEntries(void)
{
    s32 entryIndex = 0;
    EfxPoolInitializationEntryView *entry;

    goto cond;
body:
    entry = &gEfxPoolEntryAndLoadStatePrefix.entries[entryIndex];
    MI_CpuFill8(entry, 0, 0x28);
    entry->handleType = 1;
    entry->slotIndex = entryIndex;
    if (entryIndex == 0) {
        entry->prev = 0;
    } else {
        entry->prev = &gEfxPoolEntryAndLoadStatePrefix.entries[entryIndex - 1];
    }
    if (entryIndex == 15) {
        entry->next = 0;
    } else {
        entry->next = &gEfxPoolEntryAndLoadStatePrefix.entries[entryIndex + 1];
    }
    entryIndex++;
cond:
    if (entryIndex < 16) goto body;
    gEfxPoolEntryAndLoadStatePrefix.handleGenerationCounter = 0;
    gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive = 0;
    gEfxPoolEntryAndLoadStatePrefix.activeHead = 0;
    gEfxPoolEntryAndLoadStatePrefix.activeTail = 0;
    gEfxPoolEntryAndLoadStatePrefix.freeHead = &gEfxPoolEntryAndLoadStatePrefix.entries[0];
    Efx_ReleaseInstancesByType(1);
    gEfxPoolEntryAndLoadStatePrefix.b291 = 0;
}
