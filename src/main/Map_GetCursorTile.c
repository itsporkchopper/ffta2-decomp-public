#include "types.h"
typedef struct { u8 p0[7]; u8 cursorTileX, cursorTileY; } G;
extern G *gMapControl;
extern s32 Map_IsTileDataReady();
BOOL Map_GetCursorTile(u8 *tileXOut, u8 *tileYOut)
{
    if (Map_IsTileDataReady() == 0) return 0;
    *tileXOut = gMapControl->cursorTileX;
    *tileYOut = gMapControl->cursorTileY;
    return 1;
}
