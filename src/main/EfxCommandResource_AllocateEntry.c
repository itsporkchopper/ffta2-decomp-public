#include "efx_sequence_resource.h"

extern void Mem_FreeAny(EfxCommandEntryPrefix *entry);
extern EfxCommandEntryPrefix *Mem_AllocByCategory(s32 sizeBytes, s32 category);

EfxCommandEntryPrefix *EfxCommandResource_AllocateEntry(EfxCommandResource *resource,
    s32 entryIndex, s32 entryKind, s32 sizeBytes)
{
    EfxCommandEntryPrefix *entry;
    s32 entryCount;
    if (entryIndex != 0) {
        if (resource->entries[entryIndex] != 0) {
            Mem_FreeAny(resource->entries[entryIndex]);
            resource->entries[entryIndex] = 0;
        }
        goto make;
    }
    entryCount = resource->header.entryLimit;
    entryIndex = 0;
    if (entryCount == 0) entryCount = 0x10;
    goto cond;
body:
    if (resource->entries[entryIndex] != 0) goto next;
make:
    entry = Mem_AllocByCategory(sizeBytes, 0);
    if (entry == 0) return 0;
    entry->kind = entryKind;
    entry->entryIndex = entryIndex;
    resource->entries[entryIndex] = entry;
    return entry;
next:
    entryIndex++;
cond:
    if (entryIndex < entryCount) goto body;
    return 0;
}
