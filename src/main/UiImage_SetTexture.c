#include "ui_element.h"

void UiImage_SetTexture(UiImageElement *imageElement, s32 texture)
{
    imageElement->texture = (void *)texture;
}
