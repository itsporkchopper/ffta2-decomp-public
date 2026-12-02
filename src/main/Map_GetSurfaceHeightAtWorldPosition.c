#include "map_projection.h"
typedef struct { u8 tileInfoValid; u8 tileHeight; u8 p2[2]; u32 tileFlags; u8 slopeHeightDelta; u8 slopeDirectionCode; } MapTileInfoView;
extern s32 Map_IsLoaded(void);
extern void Map_WorldToTilePosition(s16 *, s16 *, s16 *, s32, s32, s32);
extern s32 Map_GetTileInfo(MapTileInfoView *, u8, u8);
extern void Map_TileToWorldPosition(s16 *, s16 *, s16 *, s32, s32, s32);
s16 Map_GetSurfaceHeightAtWorldPosition(s32 worldX, s32 worldZ)
{
    MapTileInfoView tileInfo;
    s16 tileX, tileY, tileWorldX, worldHeight, tileWorldZ;
    s32 slopeOffset;
    if (Map_IsLoaded() == 0) return 0;
    Map_WorldToTilePosition(&tileX, 0, &tileY, worldX, 0, worldZ);
    if (Map_GetTileInfo(&tileInfo, tileX, tileY) == 0) return 0;
    Map_TileToWorldPosition(&tileWorldX, &worldHeight, &tileWorldZ, tileX, tileInfo.tileHeight, tileY);
    if ((tileInfo.tileFlags & 0x40) == 0) return worldHeight;
    switch (tileInfo.slopeDirectionCode) {
    case 0:
        tileWorldZ = worldZ - (s16)(tileWorldZ - 0x10);
        slopeOffset = tileWorldZ;
        break;
    case 3:
        tileWorldX = worldX - (s16)(tileWorldX - 0x10);
        slopeOffset = tileWorldX;
        break;
    default:
        return worldHeight;
    }
    if (tileInfo.slopeHeightDelta == 1) slopeOffset = slopeOffset / 2;
    return worldHeight - slopeOffset;
}
