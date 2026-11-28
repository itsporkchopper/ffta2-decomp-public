#include "types.h"

typedef struct {
    u8 pad[0x15];
    u8 textureRectIndex;
} UiImageRectIndexDescriptorPrefixView;

typedef struct {
    UiImageRectIndexDescriptorPrefixView *descriptor;
} UiImageDescriptorPointerPrefixView;

u8 UiImage_GetDescriptorTextureRectIndex(UiImageDescriptorPointerPrefixView *image)
{
    return image->descriptor->textureRectIndex;
}
