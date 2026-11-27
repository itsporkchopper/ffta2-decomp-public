#include "types.h"
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void Graphics_SetAndCachePostTransform(void *p);
extern void EfxSequenceResource_ClearTable(void *p);
extern void EfxTransformResource_ClearTable(void *p);
extern void EfxNodeResource_ClearTable(void *p);
extern void EfxElementResource_ClearTable(void *p);
extern void Efx_UnlinkAndDestroyResourceByKey(void *p);
extern void EfxSequenceResource_CopyHeader(void *p);
extern void EfxSequenceResource_ProcessReleaseCommand(void *p);
extern void EfxSequenceResource_CopyCommandHeader(void *p, s32 n);
extern void EfxSequenceResource_ProcessCommandRelease(void *p);
extern void EfxSequenceResource_CopyCommandEntry(void *p, s32 n);
extern void EfxTransformResource_Copy(void *p, s32 n);
extern void EfxNodeResource_Copy(void *p, s32 n);
extern void EfxNode_ProcessClearCommand(void *p);
extern void EfxElementResource_Copy(void *p, s32 n);
extern void Efx_ReadOrCreateResourcePayload(void *p);
extern void Efx_IgnoreResourceCommand(void *p);
extern void EfxTransform_SetSharedAttachmentOffset(s32 a, s32 b, s32 c);
extern u8 gEfxResourceCommandInputTransformMatrix[];
typedef struct { u16 chunkClass; u16 commandId; u32 relocationBase; u8 payload[4]; } EfxResourceCommandPrefix;
void Efx_ParseResourceCommand(EfxResourceCommandPrefix *chunk, s32 chunkBytes)
{
    u8 attachmentOffsetSelector;
    u8 inputTransformMatrix[0x40];
    u32 e, attachmentOffsetYWord, attachmentOffsetXWord;
    u16 resourceKeyWords[2];
    switch (chunk->commandId) {
    case 0x401:
        MI_CpuCopy8(chunk->payload, inputTransformMatrix, 0x40);
        Graphics_SetAndCachePostTransform(inputTransformMatrix);
        MI_CpuCopy8(inputTransformMatrix, gEfxResourceCommandInputTransformMatrix, 0x40);
        break;
    case 0x500: EfxSequenceResource_ClearTable(chunk); break;
    case 0x510: EfxTransformResource_ClearTable(chunk); break;
    case 0x520: EfxNodeResource_ClearTable(chunk); break;
    case 0x530: EfxElementResource_ClearTable(chunk); break;
    case 0x540:
        MI_CpuCopy8(chunk->payload, resourceKeyWords, 4);
        Efx_UnlinkAndDestroyResourceByKey(resourceKeyWords);
        break;
    case 0x600: EfxSequenceResource_CopyHeader(chunk->payload); break;
    case 0x601: EfxSequenceResource_ProcessReleaseCommand(chunk->payload); break;
    case 0x610: EfxSequenceResource_CopyCommandHeader(chunk->payload, chunkBytes - 0xc); break;
    case 0x611: EfxSequenceResource_ProcessCommandRelease(chunk->payload); break;
    case 0x620: EfxSequenceResource_CopyCommandEntry(chunk->payload, chunkBytes - 8); break;
    case 0x700: EfxTransformResource_Copy(chunk->payload, chunkBytes - 0xc); break;
    case 0x800: EfxNodeResource_Copy(chunk->payload, chunkBytes - 0xc); break;
    case 0x900: EfxNode_ProcessClearCommand(chunk->payload); break;
    case 0xa00: EfxElementResource_Copy(chunk->payload, chunkBytes - 0xc); break;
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
