#include "efx_pool_entries.h"

extern u32 EfxPool_TryReleaseEntry(EfxPoolEntry *);

static inline EfxPoolEntry *find(u32 handle)
{
    EfxPoolEntry *entry;
    EfxPoolHandleBits *h = (EfxPoolHandleBits *)&handle;
    if (h->slotIndex >= 16) {
        entry = 0;
    } else {
        entry = &gEfxPoolEntryAndLoadStatePrefix.entries[h->slotIndex];
        if (entry->handle.value != handle) {
            entry = 0;
        }
    }
    return entry;
}

u32 EfxPool_RequestRelease(u32 handle)
{
    EfxPoolEntry *entry;

    if (handle == 0) {
        return 0;
    }
    entry = find(handle);
    if (entry == 0) {
        return 0;
    }
    if (EfxPool_TryReleaseEntry(entry) == 1) {
        if (entry->prev != 0) {
            entry->prev->next = entry->next;
        } else {
            gEfxPoolEntryAndLoadStatePrefix.activeHead = entry->next;
        }
        if (entry->next != 0) {
            entry->next->prev = entry->prev;
        } else {
            gEfxPoolEntryAndLoadStatePrefix.activeTail = entry->prev;
        }
        entry->prev = 0;
        entry->next = gEfxPoolEntryAndLoadStatePrefix.freeHead;
        if (gEfxPoolEntryAndLoadStatePrefix.freeHead != 0) {
            gEfxPoolEntryAndLoadStatePrefix.freeHead->prev = entry;
        }
        entry->handle.value &= 0xf000003f;
        entry->instance = 0;
        gEfxPoolEntryAndLoadStatePrefix.freeHead = entry;
    }
    return 1;
}
