#include "efx_resource_node.h"

extern void MI_CpuCopy8(void *, void *, u32);
extern EfxResourceNode *Mem_AllocByCategory(u32, u32);

u8 *Efx_ReadOrCreateResourcePayload(u8 *chunkBody)
{
    u8 *payloadCursor = chunkBody;
    EfxResourceNode *resourceNode;
    EfxResourceKey resourceKey;

    MI_CpuCopy8(payloadCursor, &resourceKey, sizeof(resourceKey));
    payloadCursor += sizeof(resourceKey);
    resourceNode = Efx_FindResourceNodeByKey(&resourceKey);
    if (resourceNode != 0) {
        return Efx_ReadResourcePayloadByKind(resourceNode, payloadCursor);
    }
    switch (resourceKey.resourceKind) {
    case 0x54:
        resourceNode = Mem_AllocByCategory(0x190, 0);
        Efx_InitializeMeshResourceDescriptor((struct EfxMeshResourceDescriptorAccessView *)resourceNode, &resourceKey);
        payloadCursor = Efx_ReadMeshResourcePayload((struct EfxMeshPayloadAccessView *)resourceNode, payloadCursor);
        break;
    case 0x52:
        resourceNode = Mem_AllocByCategory(0xc8, 0);
        Efx_InitializeTextureResourceDescriptor((struct EfxTextureDescriptorInitializationView *)resourceNode, &resourceKey);
        payloadCursor = Efx_ReadTextureResourcePayload((struct EfxTexturePayloadAccessView *)resourceNode, (s8 *)payloadCursor);
        break;
    case 0x50:
        resourceNode = Mem_AllocByCategory(0x28, 0);
        Efx_InitializeSpriteResourceDescriptor((struct EfxSpriteDescriptorInitializationView *)resourceNode, &resourceKey);
        payloadCursor = Efx_ReadSpriteResourcePayload((struct EfxSpritePayloadReadView *)resourceNode, payloadCursor);
        break;
    case 0x51:
        resourceNode = Mem_AllocByCategory(0x1c, 0);
        Efx_InitializeSpriteSequenceResourceDescriptor((struct EfxSpriteSequenceDescriptorInitializationView *)resourceNode, &resourceKey);
        payloadCursor = Efx_ReadSpriteSequenceResourcePayload((struct EfxSpriteSequenceResource *)resourceNode, payloadCursor);
        break;
    case 0x5b:
        resourceNode = Mem_AllocByCategory(0x24, 0);
        Color_InitializeTransferResourceDescriptor((struct TransferResourceInitializationView *)resourceNode, &resourceKey);
        payloadCursor = Color_ReadTransferResourcePayload((struct TransferResourceDescriptor *)resourceNode, payloadCursor);
        break;
    case 0x5c:
        resourceNode = Mem_AllocByCategory(0x24, 0);
        Efx_InitializeOamSpriteResourceDescriptor((struct EfxOamSpriteResourceView *)resourceNode, &resourceKey);
        payloadCursor = Efx_ReadOamSpriteResourcePayload((struct EfxOamSpriteResourcePayloadView *)resourceNode, payloadCursor);
        break;
    case 0x5d:
        resourceNode = Mem_AllocByCategory(0x30, 0);
        Efx_InitializeBg3PayloadState((struct EfxBg3PayloadInitializationView *)resourceNode, &resourceKey);
        payloadCursor = Efx_ReadBg3ResourcePayload((struct EfxBg3PayloadReadView *)resourceNode, payloadCursor);
        break;
    case 0x53:
    case 0x55:
    case 0x57:
    case 0x5a:
        break;
    default:
        return 0;
    }
    if (gEfxCurrentResourceNodeListPointerStorage->head == 0) {
        gEfxCurrentResourceNodeListPointerStorage->head = resourceNode;
        gEfxCurrentResourceNodeListPointerStorage->tail = resourceNode;
        resourceNode->prev = 0;
        resourceNode->next = 0;
    } else {
        gEfxCurrentResourceNodeListPointerStorage->tail->next = resourceNode;
        resourceNode->prev = gEfxCurrentResourceNodeListPointerStorage->tail;
        resourceNode->next = 0;
        gEfxCurrentResourceNodeListPointerStorage->tail = resourceNode;
    }
    gEfxCurrentResourceNodeListPointerStorage->appendedNodeCount++;
    return payloadCursor;
}
