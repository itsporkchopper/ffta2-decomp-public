#include "types.h"
extern s32 Map_IsTileCellValid(u32 tileX, u32 tileY);
extern u32 Map_GetMaskedTileFlags(u32 tileX, u32 tileY);
s32 MapCursor_IsTileSelectable(u32 rawTileX, u32 rawTileY) {
    u32 tileFlags;
    u32 x = rawTileX & 0xff;
    u32 y = rawTileY & 0xff;
    if (Map_IsTileCellValid(x, y) == 0) return 0;
    tileFlags = Map_GetMaskedTileFlags(x, y);
    if ((tileFlags & 8) || (tileFlags & 4)) return 0;
    return 1;
}
