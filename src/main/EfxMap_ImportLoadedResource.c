#include "efx_load_request.h"
#include "efx_packed_resource.h"
#include "efx_resource_group.h"

typedef struct {
    u32 handle;
    u32 resourceId;
    EfxResourceGroup *resourceGroup;
    u32 instanceAddress;
    u32 loadRequestIndex;
    u32 resourceByteCount;
    s8 entryState;
    u8 pad[3];
} EfxMapImportEntryView;
SYSTEM_DATA_ASSERT_SIZE(EfxMapImportEntryView, 0x1c);

extern u8 gEfxMapHandleEntries[];
extern void MI_CpuFill8(void *, u32, u32);

void EfxMap_ImportLoadedResource(EfxMapImportEntryView *entry)
{
    EfxResourceGroup resourceGroupPrototype;
    EfxResourceGroup *resourceGroup;
    s32 sequenceResourceIndex;

    MI_CpuFill8(&resourceGroupPrototype, 0, sizeof(resourceGroupPrototype));
    resourceGroupPrototype.typeIndex = 3;
    resourceGroupPrototype.resourceId = (u16)entry->resourceId;
    resourceGroup = Efx_CreateResourceGroup(&resourceGroupPrototype);
    if (resourceGroup == 0) {
        return;
    }
    entry->resourceGroup = resourceGroup;
    Efx_ParseResource(Efx_GetLoadBuffer(entry->loadRequestIndex), (s32)entry->resourceByteCount);
    Efx_ResetLoadRequest(entry->loadRequestIndex);
    sequenceResourceIndex = 0;
    goto cond;
body:
    if (resourceGroup->sequenceTable.descriptors[sequenceResourceIndex] != 0) {
        resourceGroup->firstDescriptorLastSelector =
            resourceGroup->sequenceTable.descriptors[sequenceResourceIndex]->header.lastSelector;
        goto done;
    }
    sequenceResourceIndex++;
cond:
    if (sequenceResourceIndex < 0x80) goto body;
done:
    entry->entryState = 5;
    gEfxMapHandleEntries[0xe4] = 0;
}
