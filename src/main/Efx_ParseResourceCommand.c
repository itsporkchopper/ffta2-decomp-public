#include "efx_resource_node.h"
#include "efx_packed_resource.h"
#include "efx_sequence_resource.h"
#include "efx_transform_attachment.h"
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void Graphics_SetAndCachePostTransform(void *postTransformMatrix);
extern void EfxTransformResource_ClearTable(void);
extern void EfxNodeResource_ClearTable(void);
extern void EfxElementResource_ClearTable(void);
extern u8 *EfxSequenceResource_CopyHeader(u8 *source);
extern u8 *EfxSequenceResource_CopyCommandHeader(u8 *source, s32 sourceBytes);
extern u8 *EfxSequenceResource_CopyCommandEntry(s8 *source, s32 sourceBytes);
extern u8 gEfxResourceCommandInputTransformMatrix[];

void Efx_ParseResourceCommand(EfxResourceChunkHeader *chunk, s32 chunkBytes)
{
    u8 attachmentOffsetSelector;
    u8 inputTransformMatrix[0x40];
    u32 e, attachmentOffsetYWord, attachmentOffsetXWord;
    EfxResourceKey resourceKey;
    switch (chunk->commandId) {
    case 0x401:
        MI_CpuCopy8(chunk->payload, inputTransformMatrix, 0x40);
        Graphics_SetAndCachePostTransform(inputTransformMatrix);
        MI_CpuCopy8(inputTransformMatrix, gEfxResourceCommandInputTransformMatrix, 0x40);
        break;
    case 0x500: EfxSequenceResource_ClearTable(); break;
    case 0x510: EfxTransformResource_ClearTable(); break;
    case 0x520: EfxNodeResource_ClearTable(); break;
    case 0x530: EfxElementResource_ClearTable(); break;
    case 0x540:
        MI_CpuCopy8(chunk->payload, &resourceKey, sizeof(resourceKey));
        Efx_UnlinkAndDestroyResourceByKey(&resourceKey);
        break;
    case 0x600: EfxSequenceResource_CopyHeader(chunk->payload); break;
    case 0x601: EfxSequenceResource_ProcessReleaseCommand(chunk->payload); break;
    case 0x610: EfxSequenceResource_CopyCommandHeader(chunk->payload, chunkBytes - 0xc); break;
    case 0x611: EfxSequenceResource_ProcessCommandRelease(chunk->payload); break;
    case 0x620: EfxSequenceResource_CopyCommandEntry((s8 *)chunk->payload, chunkBytes - 8); break;
    case 0x700: EfxTransformResource_Copy((EfxPackedResourceHeader *)chunk->payload, chunkBytes - 0xc); break;
    case 0x800: EfxNodeResource_Copy((EfxPackedResourceHeader *)chunk->payload, chunkBytes - 0xc); break;
    case 0x900: EfxNode_ProcessClearCommand(chunk->payload); break;
    case 0xa00: EfxElementResource_Copy((EfxPackedResourceHeader *)chunk->payload, chunkBytes - 0xc); break;
    case 0xb00: Efx_ReadOrCreateResourcePayload(chunk->payload); break;
    case 0x1000: Efx_IgnoreResourceCommand(chunk->payload); break;
    case 0x5000:
        MI_CpuCopy8(chunk->payload, &attachmentOffsetSelector, 1);
        MI_CpuCopy8(chunk->payload + 1, &attachmentOffsetXWord, 4);
        MI_CpuCopy8(chunk->payload + 5, &attachmentOffsetYWord, 4);
        MI_CpuCopy8(chunk->payload + 9, &e, 4);
        if (attachmentOffsetSelector == 0) EfxTransform_SetSharedAttachmentOffset(0, (s8)attachmentOffsetXWord, (s8)attachmentOffsetYWord);
        break;
    }
}
