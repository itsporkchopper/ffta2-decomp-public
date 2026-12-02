#include "types.h"
typedef struct {
    u8 p0[0x10]; u32 frameRecords, textureResourceIds, textureResourceAddresses; u16 frameRecordCount; u8 textureResourceCount, f1f; u32 logicalFrameCount; s16 fl : 1;
} EfxSpriteResource;
extern s32 Mem_FreeAny(s32 address);
void Efx_ReleaseSpriteResourcePayload(EfxSpriteResource *spriteResource) {
    if (spriteResource->fl == 0) {
        if (spriteResource->frameRecords) Mem_FreeAny(spriteResource->frameRecords);
        if (spriteResource->textureResourceIds) Mem_FreeAny(spriteResource->textureResourceIds);
        if (spriteResource->textureResourceAddresses) Mem_FreeAny(spriteResource->textureResourceAddresses);
    }
    spriteResource->frameRecords = 0; spriteResource->textureResourceIds = 0; spriteResource->textureResourceAddresses = 0;
    spriteResource->frameRecordCount = 0; spriteResource->logicalFrameCount = 0; spriteResource->textureResourceCount = 0; spriteResource->f1f = 0;
    spriteResource->fl = 0;
}
