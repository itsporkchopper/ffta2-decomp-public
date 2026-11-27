#include "types.h"

typedef struct {
    u32 handle;
    u32 resourceId;
    u32 resourceGroupAddress;
    u32 instanceAddress;
    u32 loadRequestIndex;
    u32 resourceByteCount;
    s8 entryState;
    u8 pad[3];
} EfxMapImportEntryView;

struct P {
    u8 pad[0x16];
    u8 lo : 4;
    u8 hi : 4;
};

typedef struct {
    u8 pad0[2];
    u8 lo : 4;
    u8 hi : 4;
    u8 pad3[0x1d];
    struct P *sequenceResources[0x80];
} EfxMapImportResourceGroupPrefixView;

extern u8 gEfxMapHandleEntries[];
extern void MI_CpuFill8(void *, u32, u32);
extern EfxMapImportResourceGroupPrefixView *Efx_CreateResourceGroup(void *);
extern u32 Efx_GetLoadBuffer(u32);
extern void Efx_ParseResource(u32, u32);
extern void Efx_ResetLoadRequest(u32);

void EfxMap_ImportLoadedResource(EfxMapImportEntryView *entry)
{
    u8 resourceGroupPrototypeBytes[0x24c];
    EfxMapImportResourceGroupPrefixView *resourceGroup;
    s32 sequenceResourceIndex;

    MI_CpuFill8(resourceGroupPrototypeBytes, 0, 0x24c);
    resourceGroupPrototypeBytes[0] = 3;
    *(u16 *)(resourceGroupPrototypeBytes + 4) = entry->resourceId;
    resourceGroup = Efx_CreateResourceGroup(resourceGroupPrototypeBytes);
    if (resourceGroup == 0) {
        return;
    }
    entry->resourceGroupAddress = (u32)resourceGroup;
    Efx_ParseResource(Efx_GetLoadBuffer(entry->loadRequestIndex), entry->resourceByteCount);
    Efx_ResetLoadRequest(entry->loadRequestIndex);
    sequenceResourceIndex = 0;
    goto cond;
body:
    if (resourceGroup->sequenceResources[sequenceResourceIndex] != 0) {
        resourceGroup->hi = resourceGroup->sequenceResources[sequenceResourceIndex]->hi;
        goto done;
    }
    sequenceResourceIndex++;
cond:
    if (sequenceResourceIndex < 0x80) goto body;
done:
    entry->entryState = 5;
    gEfxMapHandleEntries[0xe4] = 0;
}
