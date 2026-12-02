#include "map_tile_info.h"

s32 Map_GetTileInfoSurfaceHeight(MapTileInfoView *tileInfo)
{
    if ((tileInfo->tileFlags & 0x40) == 0) {
        return tileInfo->tileHeight << 4;
    }
    return (tileInfo->tileHeight << 4) - ((tileInfo->slopeCodes[0] << 4) >> 1);
}
