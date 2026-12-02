#include "map_tile_info.h"
extern s32 Map_IsTileDataReady();
extern void MI_CpuFill8();
extern BOOL Map_IsTileCellValid();
extern u8 Map_GetTileHeight();
extern u32 Map_GetMaskedTileFlags();
extern BOOL Map_GetTileSlopeCodes();
BOOL Map_GetTileInfo(MapTileInfoView *tileInfo, s32 tileX, s32 tileY)
{
    MI_CpuFill8(tileInfo, 0, 0xc);
    if (Map_IsTileDataReady() == 0) return 0;
    if (Map_IsTileCellValid(tileX, tileY) == 0) {
        MI_CpuFill8(tileInfo, 0, 0xc);
        return 0;
    }
    tileInfo->tileInfoValid = 1;
    tileInfo->tileHeight = Map_GetTileHeight(tileX, tileY);
    tileInfo->tileFlags = Map_GetMaskedTileFlags(tileX, tileY);
    if (tileInfo->tileFlags & 0x40) {
        Map_GetTileSlopeCodes(tileInfo->slopeCodes, tileX, tileY);
    }
    return 1;
}
