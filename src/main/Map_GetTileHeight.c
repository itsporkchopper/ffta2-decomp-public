#include "types.h"
typedef struct { u8 p0[0xf4]; void *fF4; } G;
extern G *gMapControl;
extern s32 Map_IsTileDataReady();
extern u8 *Map_GetCell();
u8 Map_GetTileHeight(s32 a, s32 b)
{
    u8 *e;
    if (Map_IsTileDataReady() == 0) return 0;
    e = Map_GetCell(gMapControl->fF4, a, b);
    if (e == 0) return 0;
    return *e;
}
