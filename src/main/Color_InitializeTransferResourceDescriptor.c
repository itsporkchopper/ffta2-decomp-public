#include "efx_resource_node.h"

typedef struct TransferResourceInitializationView {
    u32 f0, f4, f8;
    s16 resourceKeyId;
    s8 resourceKind, resourceId;
    u16 f10;
    u8 f12;
    u32 payloadByteCount;
    u32 payloadBuffer;
    s32 f1c;
    u32 f20;
} TransferResourceDescriptor;

extern void Color_ReleaseTransferResourcePayload(TransferResourceDescriptor *descriptor);

void Color_InitializeTransferResourceDescriptor(TransferResourceDescriptor *descriptor, EfxResourceKey *resourceKey)
{
    descriptor->f0 = 0;
    descriptor->f4 = 0;
    descriptor->f8 = 0;
    descriptor->resourceKeyId = resourceKey->resourceKeyId;
    descriptor->resourceKind = resourceKey->resourceKind;
    descriptor->resourceId = resourceKey->resourceId;
    descriptor->payloadBuffer = 0;
    descriptor->f1c = -1;
    descriptor->f20 = 0;
    Color_ReleaseTransferResourcePayload(descriptor);
}
