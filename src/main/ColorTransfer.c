#include "types.h"

typedef struct {
    u8 prefixStorage[0x14];
    u32 byteCount;
    u16 *source;
    s32 transferAddress;
    u16 *modulated;
} ColorTransferBuffer;

typedef struct {
    u32 requested;
    u8 tailStorage[4];
} ColorFallbackState;

ColorFallbackState gColorZeroAddressAllocationFallbackRequestStorage = {0};

extern s32 Heap_AllocById(s32, u32);
extern s32 TransferQueue_Push(u32, u32, u32, u32);

s32 Color_AllocateAndQueueTransferBuffer(ColorTransferBuffer *s)
{
    if (s->source == 0) {
        return 0;
    }
    s->transferAddress = Heap_AllocById(5, s->byteCount);
    if (s->transferAddress == -1) {
        switch (gColorZeroAddressAllocationFallbackRequestStorage.requested) {
        default:
            s->transferAddress = 0;
            gColorZeroAddressAllocationFallbackRequestStorage.requested = 0;
            break;
        case 0:
            s->transferAddress = 0x100;
            s->byteCount = 0x100;
            break;
        }
    }
    TransferQueue_Push(14, s->transferAddress, (u32)s->source, s->byteCount);
    return 1;
}

#pragma push
#pragma opt_propagation off
void Color_ModulateBgr555AndQueueTransfer(ColorTransferBuffer *s, u8 *m)
{
    u16 *src;
    u32 i;
    u16 *dst;

    if (s == 0) return;
    src = s->source;
    dst = s->modulated;
    i = 0;
    goto cond;
body:
    {
        u16 c;
        u16 r, g, b;
        c = *src++;
        {
            u32 gg = c >> 5;
            r = (s16)(c & 0x1f) * m[0] / 31;
            g = (s16)(gg & 0x1f) * m[1] / 31;
            b = (s16)((c >> 10) & 0x1f) * m[2] / 31;
        }
        *dst++ = r | ((b << 10) | (g << 5));
    }
    i++;
cond:
    if (i < s->byteCount >> 1) goto body;
    TransferQueue_Push(14, s->transferAddress, (u32)s->modulated, s->byteCount);
}
#pragma pop

void Color_RequestZeroAddressAllocationFallback(void)
{
    gColorZeroAddressAllocationFallbackRequestStorage.requested = 1;
}
