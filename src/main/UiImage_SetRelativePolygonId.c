#include "ui_element.h"

void UiImage_SetRelativePolygonId(UiImageElement *image, u8 polygonIdOffset)
{
    image->polygonId = polygonIdOffset + 0x1c;
}
