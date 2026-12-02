#include "efx_resource_node.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#include "types.h"
typedef struct EfxSpritePayloadReadView { u8 p0[0x10]; u8 *frameRecords; u8 *textureResourceIds; u32 *textureResourceAddresses; u16 frameRecordCount; u8 textureResourceCount; u8 f1f; u32 logicalFrameCount; } EfxSpritePayloadReadView;
extern void Efx_ReleaseSpriteResourcePayload();
extern void MI_CpuCopy8();
extern u8 *Mem_AllocByCategory();
u8 *Efx_ReadSpriteResourcePayload(EfxSpritePayloadReadView *spriteResource, u8 *payload) {
    u8 *payloadCursor;
    s32 tableIndex, textureResourceCount, j;
    Efx_ReleaseSpriteResourcePayload(spriteResource);
    MI_CpuCopy8(payload, &spriteResource->frameRecordCount, 2);
    spriteResource->textureResourceCount = ((s8 *)payload)[2];
    spriteResource->f1f = ((s8 *)payload)[3];
    MI_CpuCopy8(payload + 4, &spriteResource->logicalFrameCount, 4);
    payloadCursor = payload + 8;
    spriteResource->frameRecords = Mem_AllocByCategory(spriteResource->frameRecordCount << 7, 0);
    tableIndex = 0;
    goto c1;
b1:
    {
        MI_CpuCopy8(payloadCursor, spriteResource->frameRecords + (tableIndex << 7), 0x40);
        MI_CpuCopy8(payloadCursor + 0x40, spriteResource->frameRecords + (tableIndex << 7) + 0x40, 0x20);
        MI_CpuCopy8(payloadCursor + 0x60, spriteResource->frameRecords + (tableIndex << 7) + 0x60, 4);
        MI_CpuCopy8(payloadCursor + 0x64, spriteResource->frameRecords + (tableIndex << 7) + 0x64, 8);
        MI_CpuCopy8(payloadCursor + 0x6c, spriteResource->frameRecords + (tableIndex << 7) + 0x6c, 4);
        payloadCursor += 0x70;
        tableIndex++;
    }
c1:
    if (tableIndex < spriteResource->frameRecordCount) goto b1;
    spriteResource->textureResourceIds = Mem_AllocByCategory(spriteResource->textureResourceCount, 0);
    MI_CpuCopy8(payloadCursor, spriteResource->textureResourceIds, spriteResource->textureResourceCount);
    textureResourceCount = spriteResource->textureResourceCount;
    spriteResource->textureResourceAddresses = (u32 *)Mem_AllocByCategory(textureResourceCount << 2, 0);
    tableIndex = 0;
    goto c2;
b2:
    spriteResource->textureResourceAddresses[tableIndex] = (u32)Efx_FindResourceNodeByKeyParts(0, 0x52, spriteResource->textureResourceIds[tableIndex]);
    tableIndex++;
c2:
    if (tableIndex < spriteResource->textureResourceCount) goto b2;
    return payloadCursor + textureResourceCount;
}
