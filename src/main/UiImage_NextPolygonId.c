#include "types.h"

extern u8 data_0211d360;

u8 UiImage_NextPolygonId(void)
{
    u8 polygonId;
    if (data_0211d360 < 5) data_0211d360 = 5;
    polygonId = data_0211d360;
    data_0211d360++;
    if (data_0211d360 > 0x14) data_0211d360 = 5;
    return polygonId;
}
