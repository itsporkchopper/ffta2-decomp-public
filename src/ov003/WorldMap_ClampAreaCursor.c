#include "world_map_state.h"
extern WorldMapState *gWorldMap;
void WorldMap_ClampAreaCursor(s32 *cursorWords) {
    s32 areaOffsetX = gWorldMap->areaTranslationX;
    s32 areaOffsetY = gWorldMap->areaTranslationY;
    s32 x = cursorWords[1] + areaOffsetX;
    s32 y = cursorWords[2] + areaOffsetY;
    if (x > 0xf8000) cursorWords[1] = 0xf8000 - areaOffsetX;
    if (x < 0x8000) cursorWords[1] = 0x8000 - gWorldMap->areaTranslationX;
    if (y < 0x8000) cursorWords[2] = 0x8000 - gWorldMap->areaTranslationY;
    if (y > 0xb8000) cursorWords[2] = 0xb8000 - gWorldMap->areaTranslationY;
}
