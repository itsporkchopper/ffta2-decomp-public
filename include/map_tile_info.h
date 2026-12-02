#ifndef FFTA2_MAP_TILE_INFO_H
#define FFTA2_MAP_TILE_INFO_H

#include "assert_size.h"
#include "types.h"

typedef struct {
    u8 tileInfoValid;
    u8 tileHeight;
    u8 pad[2];
    u32 tileFlags;
    u8 slopeCodes[4];
} MapTileInfoView;
SYSTEM_DATA_ASSERT_SIZE(MapTileInfoView, 0xc);

BOOL Map_GetTileInfo(MapTileInfoView *tileInfo, s32 tileX, s32 tileY);
s32 Map_GetTileInfoSurfaceHeight(MapTileInfoView *tileInfo);

#endif
