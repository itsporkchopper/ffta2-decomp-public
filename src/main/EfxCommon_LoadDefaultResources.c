#include "efx_packed_resource.h"
#include "efx_resource_group.h"

extern u32 Efx_GetResourceFileSize(u32, u32);
extern u32 Mem_AllocTailByCategory(u32, u32);
extern void Efx_ReadCommonResource(u32, u32, u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void Mem_FreeAny(u32);
extern void EfxCommon_LoadAuxiliaryResources(void);

void EfxCommon_LoadDefaultResources(void)
{
    EfxResourceGroup resourceGroupPrototype;
    u32 resourceFileSize;
    u32 resourceBuffer;

    resourceFileSize = Efx_GetResourceFileSize(0, 1);
    resourceBuffer = Mem_AllocTailByCategory(resourceFileSize, 2);
    Efx_ReadCommonResource(0, 0, resourceFileSize, resourceBuffer);
    MI_CpuFill8(&resourceGroupPrototype, 0, sizeof(resourceGroupPrototype));
    resourceGroupPrototype.typeIndex = 2;
    resourceGroupPrototype.resourceId = 0;
    Efx_CreateResourceGroup(&resourceGroupPrototype);
    Efx_ParseResource((u8 *)resourceBuffer, (s32)resourceFileSize);
    Mem_FreeAny(resourceBuffer);
    EfxCommon_LoadAuxiliaryResources();
}
