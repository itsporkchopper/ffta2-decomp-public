#include "ui_element.h"

u8 UiImage_GetDescriptorTextureRectIndex(UiImageElement *image)
{
    return ((UiImageElementDescriptor *)image->header.descriptor)->rectIndex;
}
