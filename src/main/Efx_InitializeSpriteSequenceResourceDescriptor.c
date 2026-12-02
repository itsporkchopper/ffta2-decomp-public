#include "efx_resource_node.h"

typedef struct EfxSpriteSequenceDescriptorInitializationView {
    u32 nextResourceAddress, previousResourceAddress, f8;
    s16 resourceKeyId; s8 resourceKind; s8 resourceId;
    u16 n10, n12, n14;
    u16 borrowsPayloadData : 1;
    u32 entries;
} EfxSpriteSequenceResource;
extern void Efx_ClearSpriteSequenceResourcePayload(EfxSpriteSequenceResource *);

void Efx_InitializeSpriteSequenceResourceDescriptor(EfxSpriteSequenceResource *sequenceResource, EfxResourceKey *resourceKey) {
    sequenceResource->nextResourceAddress = 0;
    sequenceResource->previousResourceAddress = 0;
    sequenceResource->f8 = 0;
    sequenceResource->resourceKeyId = resourceKey->resourceKeyId;
    sequenceResource->resourceKind = resourceKey->resourceKind;
    sequenceResource->resourceId = resourceKey->resourceId;
    sequenceResource->entries = 0;
    sequenceResource->borrowsPayloadData = 0;
    Efx_ClearSpriteSequenceResourcePayload(sequenceResource);
}
