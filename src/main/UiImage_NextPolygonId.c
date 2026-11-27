#include "types.h"

extern u8 gUiImageNextPolygonIdStorage;

u8 UiImage_NextPolygonId(void)
{
    u8 polygonId;
    if (gUiImageNextPolygonIdStorage < 5) gUiImageNextPolygonIdStorage = 5;
    polygonId = gUiImageNextPolygonIdStorage;
    gUiImageNextPolygonIdStorage++;
    if (gUiImageNextPolygonIdStorage > 0x14) gUiImageNextPolygonIdStorage = 5;
    return polygonId;
}
