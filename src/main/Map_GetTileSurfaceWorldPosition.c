#include "map_projection.h"
typedef struct { u8 f0; u8 tileHeight; u8 p2[2]; u32 tileFlags; u8 slopeCode; } S;
extern s32 Map_IsLoaded(void);
extern s32 Map_GetTileInfo(S *, s32, u8);
extern void Map_TileToWorldPosition(s16 *, s16 *, s16 *, s32, s32, s32);
#ifdef __MWERKS__
/* ARM9 reads the low byte directly from the incoming tile Y word. */
#define TILE_Y_LOW(word) (*(const u8 *)&(word))
#else
#define TILE_Y_LOW(word) ((u8)(word))
#endif

s32 Map_GetTileSurfaceWorldPosition(s16 *worldXOut, s16 *worldHeightOut, s16 *worldZOut, s32 tileX, u32 tileY)
{
    S tileInfo;
    if (Map_IsLoaded() == 0) return 0;
    if (Map_GetTileInfo(&tileInfo, tileX, TILE_Y_LOW(tileY)) == 0) {
        Map_TileToWorldPosition(worldXOut, worldHeightOut, worldZOut, tileX, 0, TILE_Y_LOW(tileY));
        return 0;
    }
    Map_TileToWorldPosition(worldXOut, worldHeightOut, worldZOut, tileX, tileInfo.tileHeight, TILE_Y_LOW(tileY));
    if (worldHeightOut != 0 && (tileInfo.tileFlags & 0x40) != 0) {
        *worldHeightOut -= tileInfo.slopeCode << 3;
    }
    return 1;
}
