#include "types.h"

typedef struct {
    u32 pad[4];
    u16 f10;
    u8 f12;
    u32 payloadByteCount;
    u32 payloadBuffer;
    s32 f1c;
    u32 f20;
} TransferResourceDescriptor;

extern void Mem_FreeAny(u32 ptr);
extern void Heap_FreeById(s32 heapIndex, s32 *address);

void Color_ReleaseTransferResourcePayload(TransferResourceDescriptor *descriptor)
{
    descriptor->f10 = 0;
    descriptor->f12 = 0;
    descriptor->payloadByteCount = 0;
    if (descriptor->payloadBuffer != 0) {
        Mem_FreeAny(descriptor->payloadBuffer);
        descriptor->payloadBuffer = 0;
    }
    if (descriptor->f20 != 0) {
        Mem_FreeAny(descriptor->f20);
        descriptor->f20 = 0;
    }
    if (descriptor->f1c != -1) {
        Heap_FreeById(5, &descriptor->f1c);
        descriptor->f1c = -1;
    }
}
