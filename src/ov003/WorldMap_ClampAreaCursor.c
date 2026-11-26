#include "types.h"
extern u8 *gWorldMap;
void WorldMap_ClampAreaCursor(s32 *cursorWords) {
    s32 areaOffsetX = *(s32 *)(gWorldMap + 0x118);
    s32 areaOffsetY = *(s32 *)(gWorldMap + 0x11c);
    s32 x = cursorWords[1] + areaOffsetX;
    s32 y = cursorWords[2] + areaOffsetY;
    if (x > 0xf8000) cursorWords[1] = 0xf8000 - areaOffsetX;
    if (x < 0x8000) cursorWords[1] = 0x8000 - *(s32 *)(gWorldMap + 0x118);
    if (y < 0x8000) cursorWords[2] = 0x8000 - *(s32 *)(gWorldMap + 0x11c);
    if (y > 0xb8000) cursorWords[2] = 0xb8000 - *(s32 *)(gWorldMap + 0x11c);
}
