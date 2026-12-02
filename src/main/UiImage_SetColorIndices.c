#include "ui_element.h"

void UiImage_SetColorIndices(UiImageElement *image, u8 firstColorIndex, u8 secondColorIndex, u32 cornerColorMode)
{
    image->cornerColorMode = cornerColorMode & 3;
    image->firstColorIndex = firstColorIndex;
    image->secondColorIndex = secondColorIndex;
}
