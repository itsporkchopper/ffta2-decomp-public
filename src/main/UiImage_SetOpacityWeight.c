#include "ui_element.h"

void UiImage_SetOpacityWeight(UiImageElement *image, u32 opacityWeight)
{
    image->header.opacityWeight = opacityWeight & 0x1f;
}
