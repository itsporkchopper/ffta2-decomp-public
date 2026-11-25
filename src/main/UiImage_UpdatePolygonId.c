#include "types.h"

typedef struct {
    u8 pad[0x1b];
    u8 polygonId;
    u8 pad1c[5];
    u8 b21;
} UiImagePolygonAccess;

extern u8 UiImage_NextPolygonId(void);
extern u8 Graphics_AdvancePolygonId(void);

void UiImage_UpdatePolygonId(UiImagePolygonAccess *image)
{
    if (image->b21 & 0x10) {
        image->polygonId = UiImage_NextPolygonId();
        return;
    }
    image->polygonId = Graphics_AdvancePolygonId();
}
