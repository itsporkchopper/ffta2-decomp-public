#include "efx_pool_entries.h"

extern void MI_CpuFill8(void *, u32, u32);
extern void Efx_ReleaseInstancesByType(u32);

#pragma opt_strength_reduction off
void EfxPool_InitializeEntries(void)
{
    s32 entryIndex = 0;
    EfxPoolEntry *entry;

    goto cond;
body:
    entry = &gEfxPoolEntryAndLoadStatePrefix.entries[entryIndex];
    MI_CpuFill8(entry, 0, 0x28);
    entry->handle.bits.type = 1;
    entry->handle.bits.slotIndex = entryIndex;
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
    gEfxPoolEntryAndLoadStatePrefix.initializationClearedByte = 0;
}
