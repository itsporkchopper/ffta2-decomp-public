#include "types.h"

typedef struct {
    u8 pad0[0xc];
    u16 width;
} UiImageWidthDescriptor;

typedef struct {
    UiImageWidthDescriptor *descriptor;
    u8 pad4[4];
    u32 lo : 22;
    u32 enabled : 1;
    u32 pad : 6;
    u32 widthOverride : 1;
    u8 padc[4];
    u16 width;
} UiImageWidthAccess;

void UiImage_SetWidthPercent(UiImageWidthAccess *image, u32 percentage)
{
    u32 widthProduct = image->descriptor->width;
    u16 storedWidth;
    widthProduct = widthProduct * percentage;
    storedWidth = widthProduct / 100;
    image->width = storedWidth;
    image->enabled = (storedWidth != 0);
    image->widthOverride = 1;
}
