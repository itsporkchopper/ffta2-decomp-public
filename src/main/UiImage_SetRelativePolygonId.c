#include "types.h"

typedef struct {
    void *p0;
    void *p4;
    u32 f8_0 : 8;
    u32 f8_1 : 8;
    u32 f8_2 : 16;
    u8 padc[8];
    s32 f14;
    u8 pad18[2];
    u8 b1a;
    u8 polygonId;
    u8 b1c;
    u8 b1d;
    u16 h1e;
} UiImageRelativePolygonIdPrefixView;

void UiImage_SetRelativePolygonId(UiImageRelativePolygonIdPrefixView *image, u8 polygonIdOffset)
{
    image->polygonId = polygonIdOffset + 0x1c;
}
