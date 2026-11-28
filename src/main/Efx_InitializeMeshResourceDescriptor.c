#include "types.h"
typedef struct { s16 resourceKeyId; s8 resourceKind; s8 resourceId; } EfxResourceKeyRecord;
typedef struct {
    u32 nextResourceAddress, previousResourceAddress, f8; s16 resourceKeyId; s8 resourceKind; s8 resourceId; u8 p0[0x20-0x10];
    u32 vertexDataAddress, directionDataAddress, colorRgbaAddress, textureCoordinatePairsAddress; u8 p1[0x170-0x30];
    u32 vertexIndicesAddress, f174, f178, f17c, textureResourceIdsAddress, textureResourceAddresses, primitiveDataBytesAddress; u32 f18c;
} EfxMeshResourceDescriptorAccessView;
extern void Efx_ClearMeshResourcePayload();
void Efx_InitializeMeshResourceDescriptor(EfxMeshResourceDescriptorAccessView *meshResource, EfxResourceKeyRecord *resourceKey) {
    meshResource->nextResourceAddress = 0; meshResource->previousResourceAddress = 0; meshResource->f8 = 0;
    meshResource->resourceKeyId = resourceKey->resourceKeyId; meshResource->resourceKind = resourceKey->resourceKind; meshResource->resourceId = resourceKey->resourceId;
    meshResource->vertexDataAddress = 0; meshResource->directionDataAddress = 0; meshResource->colorRgbaAddress = 0; meshResource->textureCoordinatePairsAddress = 0;
    meshResource->vertexIndicesAddress = 0; meshResource->f174 = 0; meshResource->f178 = 0; meshResource->f17c = 0;
    meshResource->textureResourceIdsAddress = 0; meshResource->textureResourceAddresses = 0; meshResource->primitiveDataBytesAddress = 0;
    meshResource->f18c &= ~8;
    Efx_ClearMeshResourcePayload(meshResource);
}
