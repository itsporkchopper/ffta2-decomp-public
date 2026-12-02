#include "efx_sequence_resource.h"

void EfxCommandResource_Reset(EfxCommandResource *resource, s32 commandIndex)
{
    s32 i, entryCount;
    resource->header.entryLimit = 0x10;
    entryCount = resource->header.entryLimit;
    if (entryCount == 0) entryCount = 0x10;
    i = 0;
    goto cond;
body:
    if (resource->entries[i] != 0) {
        EfxCommandResource_ReleaseEntry(resource, resource->entries[i]->entryIndex);
        resource->entries[i] = 0;
    }
    i++;
cond:
    if (i < entryCount) goto body;
    resource->header.commandIndex = commandIndex;
    resource->header.transformSetupMode = 0;
    resource->header.transformResourceIdCount = 0;
}
