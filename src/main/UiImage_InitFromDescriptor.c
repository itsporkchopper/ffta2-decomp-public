#include "types.h"

typedef struct {
    u8 pad0[0x10];
    u8 firstColorIndex;
    u8 secondColorIndex;
    u8 paletteIndexOverridePlusOne;
    u8 b13;
    u8 textureId;
    u8 rectIndex;
    u8 opacityWeight;
    u8 defaultPaletteIndex;
} UiImageDescriptorAccess;

typedef struct {
    u8 pad0[0x1c];
    u32 f1c;
} UiElementOwnerAccess;

typedef struct {
    u8 pad0[4];
    u16 width;
    u16 height;
} UiTextureRectSizeAccess;

typedef struct {
    u8 pad0[6];
    u8 textureFormat;
} UiTextureFormatAccess;

typedef struct {
    UiImageDescriptorAccess *descriptor;
    UiElementOwnerAccess *owner;
    u32 opacityWeight : 8;
    u32 f8hi : 24;
    u8 padc[8];
    UiTextureFormatAccess *texture;
    u8 pad18[2];
    u8 rectIndex;
    u8 polygonId;
    u8 paletteIndex;
    u8 paletteBank;
    u16 tintColor;
    u8 pad20;
    u8 b21;
} UiImageInitAccess;

extern UiTextureFormatAccess *UiResource_ResolveTexture(u32 resourceAddress, u32 textureId);
extern UiTextureRectSizeAccess *UiTexture_GetRect(UiTextureFormatAccess *texture, u32 rectIndex);
extern void UiImage_SetColorIndices(UiImageInitAccess *image, u32 firstColorIndex, u32 secondColorIndex, u32 cornerColorMode);

void UiImage_InitFromDescriptor(UiImageInitAccess *image, u32 resource)
{
    UiImageDescriptorAccess *descriptor = image->descriptor;
    u32 textureFormat = 0;
    UiTextureRectSizeAccess *textureRect;

    image->texture = UiResource_ResolveTexture(resource, descriptor->textureId);
    image->rectIndex = descriptor->rectIndex;
    image->opacityWeight = descriptor->opacityWeight;
    {
        u8 paletteIndex;
        if (descriptor->paletteIndexOverridePlusOne == 0) {
            paletteIndex = descriptor->defaultPaletteIndex;
        } else {
            paletteIndex = descriptor->paletteIndexOverridePlusOne - 1;
        }
        image->paletteIndex = paletteIndex;
    }
    image->paletteBank = 0;
    image->polygonId = 0;
    image->b21 = (descriptor->b13 >> 4) & 3;
    image->tintColor = 0x7fff;
    UiImage_SetColorIndices(image, descriptor->firstColorIndex, descriptor->secondColorIndex, (u8)(descriptor->b13 >> 2));
    if (image->b21 & 3) {
        image->owner->f1c |= 4;
    }
    if (image->texture != 0) {
        textureRect = UiTexture_GetRect(image->texture, image->rectIndex);
        if (textureRect != 0) {
            u32 rectWidth = textureRect != 0 ? textureRect->width : 0;
            u32 rectHeight;
            if (rectWidth <= 1) {
                descriptor->b13 &= ~1;
            }
            rectHeight = textureRect != 0 ? textureRect->height : 0;
            if (rectHeight <= 1) {
                descriptor->b13 &= ~2;
            }
        }
        textureFormat = image->texture->textureFormat;
    }
    if (image->opacityWeight != 0x1f) {
        image->polygonId = 0x1c;
    }
    if (textureFormat == 1 || textureFormat == 6) {
        image->polygonId = 0x1c;
    }
}
