#include "types.h"
typedef struct { u8 p0[0x1a]; u16 highlightTileCount; } G;
extern G *gMapControl;
extern BOOL Map_GetTileDimensions();
extern void Map_ClearTileHighlightCode();
void Map_ClearAllTileHighlightCodes(void)
{
    u8 widthTiles, heightTiles;
    u32 tileX, tileY;
    if (Map_GetTileDimensions(&widthTiles, &heightTiles) == 0) return;
    tileY = 0;
    tileX = 0;
    goto oc;
ob:
    tileX = 0;
    goto ic;
ib:
    Map_ClearTileHighlightCode(tileX, tileY);
    tileX = (u8)(tileX + 1);
ic:
    if (tileX < widthTiles) goto ib;
    tileY = (u8)(tileY + 1);
oc:
    if (tileY < heightTiles) goto ob;
    gMapControl->highlightTileCount = 0;
}
