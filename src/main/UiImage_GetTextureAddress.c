#include "types.h"

typedef struct {
    u8 pad0[0xc];
    u16 h0c;
    u8 pad0e[0x2a];
    u8 *textureAddress;
} UiTextureAddressAccess;

typedef struct {
    u8 pad0[0x12];
    u8 b12;
} UiElementTextureOwnerAccess;

typedef struct {
    u32 f0;
    UiElementTextureOwnerAccess *owner;
    u8 pad[0xc];
    UiTextureAddressAccess *texture;
} UiImageTextureAccess;

u8 *UiImage_GetTextureAddress(UiImageTextureAccess *image)
{
    u8 *textureAddress;
    u32 h;
    if (image->texture == 0) {
        return 0;
    }
    h = image->texture->h0c;
    textureAddress = image->texture->textureAddress;
    if (h & 0x40) {
        textureAddress += image->owner->b12 << 7;
    } else if (h & 0x200) {
        textureAddress += image->owner->b12 << 9;
    }
    return textureAddress;
}
