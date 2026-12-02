#include "types.h"
#include "map_projection.h"
typedef struct { u8 x, y; } TileCoordinateBytePair;
extern s32 Map_GetTileInfo(void *out, u8 x, u8 y);
extern void Map_GetTileDimensions(u8 *widthTilesOut, u8 *heightTilesOut);
extern s32 Map_GetTileHeightForMovementProfile(void *movementProfile, void *tileInfo);
extern s32 abs(s32 x);
extern BOOL Battle_IsTileInfoAllowedForCollection(void *tileInfo);
#pragma opt_strength_reduction off
#pragma opt_propagation off
s32 Battle_CollectHeightLimitedRayTiles(TileCoordinateBytePair *tilePairsOut, void *movementProfile, u8 sourceTileX, u8 sourceTileY, s8 dx, s8 dy, s32 range, s32 flag) {
    struct { u8 mapHeightTiles, mapWidthTiles; u8 pad[2]; u8 tileInfo[12]; } mapTileWorkspace;
    s32 ok;
    s32 surfaceHeight;
    s32 fl;
    s32 tileCount;
    s32 i;
    s32 ddy;
    s32 absSurfaceHeight;
    s32 sourceHeight;
    s32 tileX;
    s32 ddx;
    s32 tileY;
    if (Map_GetTileInfo(mapTileWorkspace.tileInfo, sourceTileX, sourceTileY) == 0) return 0;
    Map_GetTileDimensions(&mapTileWorkspace.mapWidthTiles, &mapTileWorkspace.mapHeightTiles);
    sourceHeight = Map_GetTileHeightForMovementProfile(movementProfile, mapTileWorkspace.tileInfo);
    ddx = dx;
    ddy = dy;
    tileCount = 0;
    i = 1;
    fl = flag;
    goto cond;
body:
    tileX = sourceTileX + ddx * i;
    tileY = ddy * i + sourceTileY;
    if (tileX < 0 || tileY < 0 || tileX >= mapTileWorkspace.mapWidthTiles || tileY >= mapTileWorkspace.mapHeightTiles) goto done;
    if (Map_GetTileInfo(mapTileWorkspace.tileInfo, tileX, tileY) == 0) goto next;
    if (fl != 0) {
        surfaceHeight = Map_GetSurfaceHeightAtWorldPosition((s16)(tileX * 32 + 16), (s16)(tileY * 32 + 16));
        ok = surfaceHeight <= sourceHeight;
    } else {
        surfaceHeight = Map_GetSurfaceHeightAtWorldPosition((s16)(tileX * 32 + 16), (s16)(tileY * 32 + 16));
        ok = surfaceHeight >= sourceHeight;
    }
    absSurfaceHeight = abs(surfaceHeight);
    if (ok) {
        if (abs(absSurfaceHeight - sourceHeight) > ((range - i + 2) << 4)) goto done;
    } else {
        if (abs(sourceHeight - absSurfaceHeight) > ((range - i + 3) << 4)) goto next;
    }
    if (Battle_IsTileInfoAllowedForCollection(mapTileWorkspace.tileInfo)) {
        if (tilePairsOut != 0) {
            tilePairsOut[tileCount].x = tileX;
            tilePairsOut[tileCount].y = tileY;
        }
        tileCount++;
    }
next:
    i++;
cond:
    if (i <= range) goto body;
done:
    return tileCount;
}
