#include "types.h"
typedef struct { s16 resourceKeyId; s8 resourceKind; s8 resourceId; } EfxSpriteInitializationKeyRecord;
typedef struct {
    u32 nextResourceAddress, previousResourceAddress, f8; s16 resourceKeyId; s8 resourceKind; s8 resourceId; u32 spriteFrameRecordsAddress, textureResourceIdsAddress, textureResourcesAddress; u8 pad[0x24-0x1c];
    s16 f24;
} EfxSpriteDescriptorInitializationView;
extern void Efx_ReleaseSpriteResourcePayload();
void Efx_InitializeSpriteResourceDescriptor(EfxSpriteDescriptorInitializationView *spriteResource, EfxSpriteInitializationKeyRecord *resourceKey) {
    spriteResource->nextResourceAddress = 0; spriteResource->previousResourceAddress = 0; spriteResource->f8 = 0;
    spriteResource->resourceKeyId = resourceKey->resourceKeyId; spriteResource->resourceKind = resourceKey->resourceKind; spriteResource->resourceId = resourceKey->resourceId;
    spriteResource->spriteFrameRecordsAddress = 0; spriteResource->textureResourceIdsAddress = 0; spriteResource->textureResourcesAddress = 0;
    spriteResource->f24 &= ~1;
    Efx_ReleaseSpriteResourcePayload(spriteResource);
}
