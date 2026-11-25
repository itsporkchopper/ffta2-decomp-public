#include "types.h"

typedef struct {
    u8 pad0[0x12];
    u8 b12;
    u8 pad13[9];
    u32 f1c_0 : 1;
    u32 f1c_1 : 1;
} UiElementUploadOwnerAccess;

typedef struct {
    u8 pad0[0x38];
    s32 textureAddress;
} UiTextureUploadAccess;

typedef struct {
    u32 f0;
    UiElementUploadOwnerAccess *owner;
    u8 pad8[0xc];
    UiTextureUploadAccess *texture;
} UiImageUploadAccess;

extern void GraphicsTransfer_QueueBuffer(s32 a, s32 b, s32 c, s32 d);

void UiImage_QueueTextureUpload(UiImageUploadAccess *image, s32 uploadIndex, s32 sourceAddress, s32 byteCount)
{
    UiTextureUploadAccess *texture = image->texture;
    if (sourceAddress == 0) {
        return;
    }
    if (image->owner->f1c_1 != 0) {
        uploadIndex = image->owner->b12;
    }
    GraphicsTransfer_QueueBuffer(sourceAddress, byteCount * uploadIndex + texture->textureAddress, byteCount, 0);
}
