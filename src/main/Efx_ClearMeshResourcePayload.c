#include "types.h"
typedef struct {
    u8 p0[0x10]; u16 triangleCount, quadCount, vertexCount, directionCount, colorEntryCount, textureCoordinatePairCount, textureResourceCount, inlineRecordCount;
    u32 vertexDataAddress, directionDataAddress, colorRgbaAddress, textureCoordinatePairsAddress; u8 p1[0x170-0x30];
    u32 vertexIndicesAddress, f174, f178, f17c, textureResourceIdsAddress, textureResourceAddresses, primitiveDataBytesAddress;
    s32 hasIndexLists : 1; s32 b : 1; s32 c : 1; s32 borrowsPayloadData : 1;
} EfxMeshPayloadCleanupAccessView;
extern void Mem_FreeAny();
void Efx_ClearMeshResourcePayload(EfxMeshPayloadCleanupAccessView *meshResource) {
    if (!meshResource->borrowsPayloadData) {
        if (meshResource->vertexDataAddress) Mem_FreeAny(meshResource->vertexDataAddress);
        if (meshResource->directionDataAddress) Mem_FreeAny(meshResource->directionDataAddress);
        if (meshResource->colorRgbaAddress) Mem_FreeAny(meshResource->colorRgbaAddress);
        if (meshResource->textureCoordinatePairsAddress) Mem_FreeAny(meshResource->textureCoordinatePairsAddress);
        if (meshResource->vertexIndicesAddress) Mem_FreeAny(meshResource->vertexIndicesAddress);
        if (meshResource->f174) Mem_FreeAny(meshResource->f174);
        if (meshResource->f178) Mem_FreeAny(meshResource->f178);
        if (meshResource->f17c) Mem_FreeAny(meshResource->f17c);
        if (meshResource->textureResourceIdsAddress) Mem_FreeAny(meshResource->textureResourceIdsAddress);
        if (meshResource->primitiveDataBytesAddress) Mem_FreeAny(meshResource->primitiveDataBytesAddress);
    }
    if (meshResource->textureResourceAddresses) Mem_FreeAny(meshResource->textureResourceAddresses);
    meshResource->triangleCount = 0; meshResource->quadCount = 0; meshResource->vertexCount = 0; meshResource->directionCount = 0;
    meshResource->colorEntryCount = 0; meshResource->textureCoordinatePairCount = 0; meshResource->textureResourceCount = 0; meshResource->inlineRecordCount = 0;
    meshResource->vertexDataAddress = 0; meshResource->directionDataAddress = 0; meshResource->colorRgbaAddress = 0; meshResource->textureCoordinatePairsAddress = 0;
    meshResource->vertexIndicesAddress = 0; meshResource->f174 = 0; meshResource->f178 = 0; meshResource->f17c = 0;
    meshResource->textureResourceIdsAddress = 0; meshResource->textureResourceAddresses = 0; meshResource->primitiveDataBytesAddress = 0;
    meshResource->hasIndexLists = 0; meshResource->b = 0; meshResource->c = 0; meshResource->borrowsPayloadData = 0;
}
