#include "efx_resource_node.h"

typedef struct EfxOamSpriteResourceView {
    u32 nextResourceAddress, previousResourceAddress, f8;
    s16 resourceKeyId;
    s8 resourceKind, resourceId;
    u8 frameCount;
    u8 pad[3];
    u32 frames;
    u32 graphicsByteCount;
    u32 graphicsStagingBuffer;
    s32 graphicsDestinationAddress;
} EfxOamSpriteResourceView;

extern void Efx_ReleaseOamSpriteResourcePayload(EfxOamSpriteResourceView *resource);

void Efx_InitializeOamSpriteResourceDescriptor(EfxOamSpriteResourceView *oamSpriteResource, EfxResourceKey *resourceKey)
{
    oamSpriteResource->nextResourceAddress = 0;
    oamSpriteResource->previousResourceAddress = 0;
    oamSpriteResource->f8 = 0;
    oamSpriteResource->resourceKeyId = resourceKey->resourceKeyId;
    oamSpriteResource->resourceKind = resourceKey->resourceKind;
    oamSpriteResource->resourceId = resourceKey->resourceId;
    oamSpriteResource->frames = 0;
    oamSpriteResource->graphicsStagingBuffer = 0;
    oamSpriteResource->graphicsDestinationAddress = -1;
    Efx_ReleaseOamSpriteResourcePayload(oamSpriteResource);
}
