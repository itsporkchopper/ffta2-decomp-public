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

s32 Color_AllocateAndQueueTransferBuffer(ColorTransferBuffer *paletteResource)
{
    if (paletteResource->source == 0) {
        return 0;
    }
    paletteResource->transferAddress = Heap_AllocById(5, paletteResource->byteCount);
    if (paletteResource->transferAddress == -1) {
        switch (gColorZeroAddressAllocationFallbackRequestStorage.requested) {
        default:
            paletteResource->transferAddress = 0;
            gColorZeroAddressAllocationFallbackRequestStorage.requested = 0;
            break;
        case 0:
            paletteResource->transferAddress = 0x100;
            paletteResource->byteCount = 0x100;
            break;
        }
    }
    TransferQueue_Push(14, paletteResource->transferAddress, (u32)paletteResource->source, paletteResource->byteCount);
    return 1;
}

#include "efx_element.h"
#pragma push
#pragma opt_propagation off
void Color_ModulateBgr555AndQueueTransfer(ColorTransferBuffer *paletteResource, EfxElementRgba *rgbModulation)
{
    u16 *src;
    u32 i;
    u16 *dst;

    if (paletteResource == 0) return;
    src = paletteResource->source;
    dst = paletteResource->modulated;
    i = 0;
    goto cond;
body:
    {
        u16 sourceColor;
        u16 r, g, b;
        sourceColor = *src++;
        {
            u32 gg = sourceColor >> 5;
            r = (s16)(sourceColor & 0x1f) * rgbModulation->channels[0] / 31;
            g = (s16)(gg & 0x1f) * rgbModulation->channels[1] / 31;
            b = (s16)((sourceColor >> 10) & 0x1f) * rgbModulation->channels[2] / 31;
        }
        *dst++ = r | ((b << 10) | (g << 5));
    }
    i++;
cond:
    if (i < paletteResource->byteCount >> 1) goto body;
    TransferQueue_Push(14, paletteResource->transferAddress, (u32)paletteResource->modulated, paletteResource->byteCount);
}
#pragma pop

void Color_RequestZeroAddressAllocationFallback(void)
{
    gColorZeroAddressAllocationFallbackRequestStorage.requested = 1;
}
