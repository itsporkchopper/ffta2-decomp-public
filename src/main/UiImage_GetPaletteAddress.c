#include "types.h"

typedef struct {
    u8 pad0[0x12];
    u16 paletteStride;
} UiTexturePaletteAccess;

typedef struct {
    u8 pad[0x14];
    UiTexturePaletteAccess *texture;
    u8 pad18[4];
    u8 paletteIndex;
    u8 paletteBank;
} UiImagePaletteAccess;

extern void *UiTexture_GetPaletteAddress(UiTexturePaletteAccess *a, u32 b);

void *UiImage_GetPaletteAddress(UiImagePaletteAccess *image)
{
    UiTexturePaletteAccess *texture = image->texture;
    void *paletteAddress = UiTexture_GetPaletteAddress(texture, image->paletteBank);
    if (image->paletteBank == 0) {
        paletteAddress = (void *)((u32)paletteAddress + image->paletteIndex * texture->paletteStride);
    }
    return paletteAddress;
}
