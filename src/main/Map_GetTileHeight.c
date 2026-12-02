#include "types.h"
typedef struct { u8 p0[0xf4]; void *fF4; } G;
extern G *gMapControl;
extern s32 Map_IsTileDataReady();
extern u8 *Map_GetCell();
u8 Map_GetTileHeight(s32 tileX, s32 tileY)
{
    u8 *mapCell;
    if (Map_IsTileDataReady() == 0) return 0;
    mapCell = Map_GetCell(gMapControl->fF4, tileX, tileY);
    if (mapCell == 0) return 0;
    return *mapCell;
}
