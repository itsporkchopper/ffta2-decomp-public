#include "world_map_state.h"
typedef struct { s16 width; s16 height; s16 lookupSplitX; s16 pad; u8 leftAreaIds[16]; u8 rightAreaIds[16]; u8 map[1]; } WorldMapAreaLookupAccess;
extern WorldMapState *gWorldMap;
u32 WorldMap_GetAreaAt(s32 x, s32 y) {
    WorldMapAreaLookupAccess *areaLookup = gWorldMap->worldMiniData;
    u8 *areaIds;
    s32 cellValue, hx, hy;
    if (x < 0) return 0;
    if (y < 0) return 0;
    if (x >= areaLookup->width * 2) return 0;
    if (y >= areaLookup->height * 2) return 0;
    x = x / 2;
    areaIds = (areaLookup->lookupSplitX > x) ? areaLookup->leftAreaIds : areaLookup->rightAreaIds;
    y = y / 2;
    cellValue = areaLookup->map[y * areaLookup->width / 2 + x / 2];
    if (x & 1) cellValue = (u8)(cellValue >> 4);
    return areaIds[cellValue & 0xf];
}
