#include "types.h"
#include "map_projection.h"
extern s32 Map_GetTileInfo(void *buf, s32 x, s32 y);
extern BOOL Battle_IsTileInfoAllowedForCollection(void *buf);
extern s32 abs(s32 x);
BOOL Battle_TestAndStoreHeightLimitedTile(u8 *out, s32 x, s32 y, s32 mapWidthTiles, s32 mapHeightTiles, s32 thr, s32 ang) {
    u32 cell[3];
    if (x < 0 || y < 0 || !(x < mapWidthTiles && y < mapHeightTiles)) return 0;
    if (Map_GetTileInfo(cell, (u8)x, (u8)y) == 0) return 0;
    if (abs(Map_GetSurfaceHeightAtWorldPosition((s16)(x * 32 + 16), (s16)(y * 32 + 16)) - ang) > thr) return 0;
    if (Battle_IsTileInfoAllowedForCollection(cell) == 0) return 0;
    if (out != 0) {
        out[0] = x;
        out[1] = y;
    }
    return 1;
}
