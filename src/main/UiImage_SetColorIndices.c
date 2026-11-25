#include "types.h"

typedef struct {
    u8 pad[0x18];
    u8 firstColorIndex;
    u8 secondColorIndex;
    u8 pad1a[6];
    u8 cornerColorMode;
} UiImageColorAccess;

void UiImage_SetColorIndices(UiImageColorAccess *image, u8 firstColorIndex, u8 secondColorIndex, u32 cornerColorMode)
{
    image->cornerColorMode = cornerColorMode & 3;
    image->firstColorIndex = firstColorIndex;
    image->secondColorIndex = secondColorIndex;
}
