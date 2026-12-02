#include "types.h"
#pragma opt_propagation off
#include "efx_element.h"
typedef struct EfxBg3PaletteResourceView { u8 pad[0x20]; u16 *sourcePalette; u16 *modulatedPalette; } EfxBg3PaletteResourceView;
extern void TransferQueue_Push(s32 transferKind, s32 destination, void *sourceBuffer, u32 byteCount);

void EfxElement_ModulateAndQueueBgPalette(EfxBg3PaletteResourceView *bg3Resource, EfxElementRgba *rgbModulation)
{
    u16 *src;
    u32 i;
    u16 *dst;

    if (bg3Resource == 0) return;
    src = bg3Resource->sourcePalette;
    dst = bg3Resource->modulatedPalette;
    i = 0;
    goto cond;
body:
    {
        u16 sourceColor;
        u16 r, g, b;
        sourceColor = *src++;
        r = (s16)(sourceColor & 0x1f) * rgbModulation->channels[0] / 31;
        g = (s16)((sourceColor >> 5) & 0x1f) * rgbModulation->channels[1] / 31;
        b = (s16)((sourceColor >> 10) & 0x1f) * rgbModulation->channels[2] / 31;
        *dst++ = r | ((b << 10) | (g << 5));
    }
    i++;
cond:
    if (i < 0x100) goto body;
    TransferQueue_Push(0xf, 0, bg3Resource->modulatedPalette, 0x200);
}
