#include "types.h"
typedef struct { s16 w; s16 h; s16 lookupSplitX; s16 pad; u8 leftAreaIds[16]; u8 rightAreaIds[16]; u8 map[1]; } WorldMapAreaLookupAccess;
typedef struct { u8 pad[0xd4]; WorldMapAreaLookupAccess *areaLookup; } WorldMapAreaLookupContextAccess;
extern WorldMapAreaLookupContextAccess *gWorldMap;
u32 WorldMap_GetAreaAt(s32 x, s32 y) {
    WorldMapAreaLookupAccess *areaLookup = gWorldMap->areaLookup;
    u8 *areaIds;
    s32 cellValue, hx, hy;
    if (x < 0) return 0;
    if (y < 0) return 0;
    if (x >= areaLookup->w * 2) return 0;
    if (y >= areaLookup->h * 2) return 0;
    x = x / 2;
    areaIds = (areaLookup->lookupSplitX > x) ? areaLookup->leftAreaIds : areaLookup->rightAreaIds;
    y = y / 2;
    cellValue = areaLookup->map[y * areaLookup->w / 2 + x / 2];
    if (x & 1) cellValue = (u8)(cellValue >> 4);
    return areaIds[cellValue & 0xf];
}
