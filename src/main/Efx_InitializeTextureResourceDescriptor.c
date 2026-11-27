#include "types.h"

typedef struct { s16 resourceKeyId; s8 resourceKind; s8 resourceId; } EfxTextureInitializationKeyRecord;
typedef struct {
    u32 nextResourceAddress, previousResourceAddress, f8;
    s16 resourceKeyId; s8 resourceKind; s8 resourceId;
    u8 pad[0xa3 - 0x10];
    u8 fl;
    u8 pad2[0xb0 - 0xa4];
    u32 textureDataAddress, paletteDataAddress, textureByteOffset, paletteByteOffset;
} EfxTextureDescriptorInitializationView;
extern void Efx_ReleaseTextureResourcePayload(EfxTextureDescriptorInitializationView *);

void Efx_InitializeTextureResourceDescriptor(EfxTextureDescriptorInitializationView *textureResource, EfxTextureInitializationKeyRecord *resourceKey) {
    textureResource->nextResourceAddress = 0;
    textureResource->previousResourceAddress = 0;
    textureResource->f8 = 0;
    textureResource->resourceKeyId = resourceKey->resourceKeyId;
    textureResource->resourceKind = resourceKey->resourceKind;
    textureResource->resourceId = resourceKey->resourceId;
    textureResource->textureDataAddress = 0;
    textureResource->textureByteOffset = -1;
    textureResource->paletteDataAddress = 0;
    textureResource->paletteByteOffset = -1;
    textureResource->fl &= ~1;
    Efx_ReleaseTextureResourcePayload(textureResource);
}
