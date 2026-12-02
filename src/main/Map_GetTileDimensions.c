#include "types.h"
typedef struct { u8 p0[0x10]; u8 widthTiles, heightTiles; } G;
extern G *gMapControl;
extern s32 Map_IsTileDataReady();
BOOL Map_GetTileDimensions(u8 *widthTilesOut, u8 *heightTilesOut)
{
    if (Map_IsTileDataReady() == 0) return 0;
    *widthTilesOut = gMapControl->widthTiles;
    *heightTilesOut = gMapControl->heightTiles;
    return 1;
}
