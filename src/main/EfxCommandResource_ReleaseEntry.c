#include "efx_sequence_resource.h"

extern void Mem_FreeAny(void *);

void EfxCommandResource_ReleaseEntry(EfxCommandResource *resource, s32 entryIndex)
{
    if (resource->entries[entryIndex] == 0) return;
    Mem_FreeAny(resource->entries[entryIndex]);
    resource->entries[entryIndex] = 0;
}
