#include "ui_element.h"

typedef struct {
    u8 pad0[0xc];
    u16 flags;
    u8 pad0e[0x2a];
    u8 *textureAddress;
} UiTextureAddressAccess;

u8 *UiImage_GetTextureAddress(UiImageElement *image)
{
    u8 *textureAddress;
    u32 textureFlags;
    UiTextureAddressAccess *texture;
    if (image->texture == 0) {
        return 0;
    }
    texture = image->texture;
    textureFlags = texture->flags;
    textureAddress = texture->textureAddress;
    if (textureFlags & 0x40) {
        textureAddress += image->header.storage->currentCellIndex << 7;
    } else if (textureFlags & 0x200) {
        textureAddress += image->header.storage->currentCellIndex << 9;
    }
    return textureAddress;
}
