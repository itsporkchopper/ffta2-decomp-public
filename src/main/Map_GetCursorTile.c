#include "types.h"
typedef struct { u8 p0[7]; u8 f7, f8; } G;
extern G *gMapControl;
extern s32 Map_IsTileDataReady();
BOOL Map_GetCursorTile(u8 *a, u8 *b)
{
    if (Map_IsTileDataReady() == 0) return 0;
    *a = gMapControl->f7;
    *b = gMapControl->f8;
    return 1;
}
