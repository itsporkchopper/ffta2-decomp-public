#include "types.h"

typedef struct TransferResourceDescriptor {
    u32 pad[4];
    u16 f10;
    u8 f12;
    u32 payloadByteCount;
    u32 payloadBuffer;
    s32 f1c;
    u32 f20;
} TransferResourceDescriptor;

extern void Color_ReleaseTransferResourcePayload(TransferResourceDescriptor *descriptor);
extern void Color_AllocateAndQueueTransferBuffer(TransferResourceDescriptor *paletteResource);
extern void MI_CpuCopy8(u8 *src, void *dst, u32 n);
extern u32 Mem_AllocByCategory(u32 n, u32 category);

u8 *Color_ReadTransferResourcePayload(TransferResourceDescriptor *descriptor, u8 *p)
{
    Color_ReleaseTransferResourcePayload(descriptor);
    MI_CpuCopy8(p, &descriptor->f10, 2);
    MI_CpuCopy8(p + 2, &descriptor->f12, 1);
    MI_CpuCopy8(p + 3, &descriptor->payloadByteCount, 4);
    descriptor->payloadBuffer = Mem_AllocByCategory(descriptor->payloadByteCount, 0);
    descriptor->f20 = Mem_AllocByCategory(descriptor->payloadByteCount, 0);
    MI_CpuCopy8(p + 7, (void *)descriptor->payloadBuffer, descriptor->payloadByteCount);
    Color_AllocateAndQueueTransferBuffer(descriptor);
    return p + 7;
}
