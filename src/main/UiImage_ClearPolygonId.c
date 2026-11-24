#include "types.h"

typedef struct {
    u8 pad[0x1b];
    u8 polygonId;
} UiImagePolygonAccess;

void UiImage_ClearPolygonId(UiImagePolygonAccess *image)
{
    image->polygonId = 0;
}
