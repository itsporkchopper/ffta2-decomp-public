#include "efx_sequence_resource.h"

void EfxCommandResource_Init(EfxCommandResource *resource)
{
    s32 resourceEntryIndex, entryCount;
    resource->header.commandIndex = 0;
    resource->header.transformSetupMode = 0;
    resource->header.transformResourceIdCount = 0;
    resource->header.entryLimit = 0x10;
    entryCount = resource->header.entryLimit;
    if (entryCount == 0) entryCount = 0x10;
    resourceEntryIndex = 0;
    goto cond;
body:
    resource->entries[resourceEntryIndex] = 0;
    resourceEntryIndex++;
cond:
    if (resourceEntryIndex < entryCount) goto body;
}
