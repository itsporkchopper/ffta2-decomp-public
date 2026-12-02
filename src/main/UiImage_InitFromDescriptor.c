#include "ui_element.h"

typedef struct {
    u8 pad0[4];
    u16 width;
    u16 height;
} UiTextureRectSizeAccess;

typedef struct {
    u8 pad0[6];
    u8 textureFormat;
} UiTextureFormatAccess;

extern UiTextureFormatAccess *UiResource_ResolveTexture(u32 resourceAddress, u32 textureId);
extern UiTextureRectSizeAccess *UiTexture_GetRect(UiTextureFormatAccess *texture, u32 rectIndex);
extern void UiImage_SetColorIndices(UiImageElement *image, u32 firstColorIndex, u32 secondColorIndex, u32 cornerColorMode);

void UiImage_InitFromDescriptor(UiImageElement *image, u32 resource)
{
    UiImageElementDescriptor *descriptor = (UiImageElementDescriptor *)image->header.descriptor;
    u32 textureFormat = 0;
    UiTextureRectSizeAccess *textureRect;

    image->texture = UiResource_ResolveTexture(resource, descriptor->textureId);
    image->rectIndex = descriptor->rectIndex;
    image->header.opacityWeight = descriptor->opacityWeight;
    {
        u8 paletteIndex;
        if (descriptor->paletteIndexPlusOne == 0) {
            paletteIndex = descriptor->defaultPaletteIndex;
        } else {
            paletteIndex = descriptor->paletteIndexPlusOne - 1;
        }
        image->paletteIndex = paletteIndex;
    }
    image->paletteBank = 0;
    image->polygonId = 0;
    image->drawMode = (descriptor->drawFlags >> 4) & 3;
    image->tintColor = 0x7fff;
    UiImage_SetColorIndices(image, descriptor->firstColorIndex, descriptor->secondColorIndex, (u8)(descriptor->drawFlags >> 2));
    if (image->drawMode & 3) {
        image->header.storage->flagsWord |= 4;
    }
    if (image->texture != 0) {
        textureRect = UiTexture_GetRect(image->texture, image->rectIndex);
        if (textureRect != 0) {
            u32 rectWidth = textureRect != 0 ? textureRect->width : 0;
            u32 rectHeight;
            if (rectWidth <= 1) {
                descriptor->drawFlags &= ~1;
            }
            rectHeight = textureRect != 0 ? textureRect->height : 0;
            if (rectHeight <= 1) {
                descriptor->drawFlags &= ~2;
            }
        }
        textureFormat = ((UiTextureFormatAccess *)image->texture)->textureFormat;
    }
    if (image->header.opacityWeight != 0x1f) {
        image->polygonId = 0x1c;
    }
    if (textureFormat == 1 || textureFormat == 6) {
        image->polygonId = 0x1c;
    }
}
