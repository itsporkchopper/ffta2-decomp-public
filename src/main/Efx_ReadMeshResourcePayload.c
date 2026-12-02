#include "efx_resource_node.h"
#pragma opt_lifetimes off
#include "types.h"
typedef struct { u8 a : 1; u8 b : 1; u8 c : 1; } In;
typedef struct EfxMeshPayloadAccessView {
    u8 p00[0xc]; s16 resourceKeyId; u8 pe[2];
    u16 triangleCount, quadCount, vertexCount, directionCount, colorEntryCount, textureCoordinatePairCount, textureResourceCount, inlineRecordCount;
    u32 vertexDataAddress, directionDataAddress, colorRgbaAddress, textureCoordinatePairsAddress; u8 inlineRecords[0x170-0x30];
    u32 vertexIndicesAddress, f174, f178, f17c, textureResourceIdsAddress, textureResourceAddresses, primitiveDataBytesAddress;
    s32 hasIndexLists : 1; s32 b : 1; s32 c : 1; s32 borrowsPayloadData : 1;
} EfxMeshPayloadAccessView;
extern void Efx_ClearMeshResourcePayload(EfxMeshPayloadAccessView *);
extern void MI_CpuCopy8(void *, void *, u32);
extern void *Mem_AllocByCategory(u32, u32);
u8 *Efx_ReadMeshResourcePayload(EfxMeshPayloadAccessView *meshResource, u8 *payload) {
    u8 *payloadCursor;
    u32 n;
    s32 i;
    s32 payloadFlags;

    Efx_ClearMeshResourcePayload(meshResource);
    payloadCursor = payload;
    payloadFlags = payloadCursor[0];
    meshResource->hasIndexLists = payloadFlags & 1;
    meshResource->b = payloadFlags >> 1;
    meshResource->c = payloadFlags >> 2;
    MI_CpuCopy8(payloadCursor + 2, &meshResource->triangleCount, 2);
    MI_CpuCopy8(payloadCursor + 4, &meshResource->quadCount, 2);
    MI_CpuCopy8(payloadCursor + 6, &meshResource->vertexCount, 2);
    MI_CpuCopy8(payloadCursor + 8, &meshResource->directionCount, 2);
    MI_CpuCopy8(payloadCursor + 10, &meshResource->colorEntryCount, 2);
    MI_CpuCopy8(payloadCursor + 12, &meshResource->textureCoordinatePairCount, 2);
    MI_CpuCopy8(payloadCursor + 14, &meshResource->textureResourceCount, 2);
    MI_CpuCopy8(payloadCursor + 16, &meshResource->inlineRecordCount, 2);
    payloadCursor += 18;
    if (meshResource->vertexCount != 0) {
        n = meshResource->vertexCount << 4;
        if (meshResource->borrowsPayloadData) {
            meshResource->vertexDataAddress = (u32)payloadCursor;
        } else {
            meshResource->vertexDataAddress = (u32)Mem_AllocByCategory(n, 0);
            MI_CpuCopy8(payloadCursor, (void *)meshResource->vertexDataAddress, n);
        }
        payloadCursor += n;
        n = 0;
        goto c14;
        b14: n++;
        c14: if ((s32)n < ((volatile EfxMeshPayloadAccessView *)meshResource)->vertexCount) goto b14;
    }
    if (meshResource->directionCount != 0) {
        n = meshResource->directionCount << 4;
        if (meshResource->borrowsPayloadData) {
            meshResource->directionDataAddress = (u32)payloadCursor;
            payloadCursor += n;
        } else {
            meshResource->directionDataAddress = (u32)Mem_AllocByCategory(n, 0);
            MI_CpuCopy8(payloadCursor, (void *)meshResource->directionDataAddress, n);
            payloadCursor += n;
        }
    }
    if (meshResource->colorEntryCount != 0) {
        n = meshResource->colorEntryCount << 2;
        if (meshResource->borrowsPayloadData) {
            meshResource->colorRgbaAddress = (u32)payloadCursor;
            payloadCursor += n;
        } else {
            meshResource->colorRgbaAddress = (u32)Mem_AllocByCategory(n, 0);
            MI_CpuCopy8(payloadCursor, (void *)meshResource->colorRgbaAddress, n);
            payloadCursor += n;
        }
    }
    if (meshResource->textureCoordinatePairCount != 0) {
        n = meshResource->textureCoordinatePairCount << 3;
        if (meshResource->borrowsPayloadData) {
            meshResource->textureCoordinatePairsAddress = (u32)payloadCursor;
            payloadCursor += n;
        } else {
            meshResource->textureCoordinatePairsAddress = (u32)Mem_AllocByCategory(n, 0);
            MI_CpuCopy8(payloadCursor, (void *)meshResource->textureCoordinatePairsAddress, n);
            payloadCursor += n;
        }
    }
    if (meshResource->inlineRecordCount != 0) {
        n = meshResource->inlineRecordCount * 0x14;
        MI_CpuCopy8(payloadCursor, &meshResource->inlineRecords[0], n);
        payloadCursor += n;
    }
    if (meshResource->hasIndexLists) {
        n = meshResource->triangleCount * 3;
        n = (n + (meshResource->quadCount << 2)) << 1;
        if (meshResource->borrowsPayloadData) {
            meshResource->vertexIndicesAddress = (u32)payloadCursor;
            payloadCursor += n;
            meshResource->f174 = (u32)payloadCursor;
            payloadCursor += n;
        } else {
            meshResource->vertexIndicesAddress = (u32)Mem_AllocByCategory(n, 0);
            MI_CpuCopy8(payloadCursor, (void *)meshResource->vertexIndicesAddress, n);
            payloadCursor += n;
            meshResource->f174 = (u32)Mem_AllocByCategory(n, 0);
            MI_CpuCopy8(payloadCursor, (void *)meshResource->f174, n);
            payloadCursor += n;
        }
    }
    n = meshResource->triangleCount + meshResource->quadCount;
    if (meshResource->borrowsPayloadData) {
        meshResource->primitiveDataBytesAddress = (u32)payloadCursor;
    } else {
        meshResource->primitiveDataBytesAddress = (u32)Mem_AllocByCategory(n, 0);
        MI_CpuCopy8(payloadCursor, (void *)meshResource->primitiveDataBytesAddress, n);
    }
    payloadCursor += n;
    n = meshResource->textureResourceCount;
    if (n != 0) {
        if (meshResource->borrowsPayloadData) {
            meshResource->textureResourceIdsAddress = (u32)payloadCursor;
        } else {
            meshResource->textureResourceIdsAddress = (u32)Mem_AllocByCategory(n, 0);
            MI_CpuCopy8(payloadCursor, (void *)meshResource->textureResourceIdsAddress, n);
        }
        payloadCursor += n;
        meshResource->textureResourceAddresses = (u32)Mem_AllocByCategory(meshResource->textureResourceCount << 2, 0);
        n = 0;
        goto c1c;
        b1c: {
            ((u32 *)meshResource->textureResourceAddresses)[n] = (u32)Efx_FindResourceNodeByKeyParts(meshResource->resourceKeyId, 0x52, ((u8 *)meshResource->textureResourceIdsAddress)[n]);
            n++;
        }
        c1c: if ((s32)n < meshResource->textureResourceCount) goto b1c;
    }
    return payloadCursor;
}
