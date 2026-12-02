#include "ui_element.h"

typedef struct {
    u8 pad0[0x12];
    u16 paletteStride;
} UiTexturePaletteAccess;

extern void *UiTexture_GetPaletteAddress(UiTexturePaletteAccess *a, u32 i);

void *UiImage_GetPaletteAddress(UiImageElement *image)
{
    UiTexturePaletteAccess *texture = image->texture;
    void *paletteAddress = UiTexture_GetPaletteAddress(texture, image->paletteBank);
    if (image->paletteBank == 0) {
        paletteAddress = (void *)((u32)paletteAddress + image->paletteIndex * texture->paletteStride);
    }
    return paletteAddress;
}
