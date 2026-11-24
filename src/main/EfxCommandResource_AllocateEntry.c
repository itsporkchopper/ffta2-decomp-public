#include "types.h"
typedef struct { u8 entryIndex, entryType; } E;
typedef struct { u8 f0, f1, f2, entryCount; u32 pad[4]; E *entries[1]; } S;
extern void Mem_FreeAny(E *);
extern E *Mem_AllocByCategory(s32, s32);
E *EfxCommandResource_AllocateEntry(S *resource, s32 entryIndex, u8 entryType, s32 sizeBytes) {
    E *entry;
    s32 entryCount;
    if (entryIndex != 0) {
        if (resource->entries[entryIndex] != 0) {
            Mem_FreeAny(resource->entries[entryIndex]);
            resource->entries[entryIndex] = 0;
        }
        goto make;
    }
    entryCount = resource->entryCount;
    entryIndex = 0;
    if (entryCount == 0) entryCount = 0x10;
    goto cond;
body:
    if (resource->entries[entryIndex] != 0) goto next;
make:
    entry = Mem_AllocByCategory(sizeBytes, 0);
    if (entry == 0) return 0;
    entry->entryType = entryType;
    entry->entryIndex = entryIndex;
    resource->entries[entryIndex] = entry;
    return entry;
next:
    entryIndex++;
cond:
    if (entryIndex < entryCount) goto body;
    return 0;
}
