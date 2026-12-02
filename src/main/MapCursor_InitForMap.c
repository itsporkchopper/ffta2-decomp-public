#include "types.h"
extern void Map_GetTileBounds(u8 *out);
extern void Map_GetViewBounds(s16 *out);
extern s32 MapCursor_IsTileSelectable(u32 rawTileX, u32 rawTileY);
void MapCursor_InitForMap(u8 *cursor) {
    u8 tileBounds[4];
    s16 viewBounds[4];
    u32 x, y;
    Map_GetTileBounds(tileBounds);
    cursor[0x12] = tileBounds[0];
    cursor[0x13] = tileBounds[1];
    cursor[0x14] = tileBounds[0] + tileBounds[2];
    cursor[0x15] = tileBounds[1] + tileBounds[3];
    Map_GetViewBounds(viewBounds);
    *(s16 *)(cursor + 0xa) = viewBounds[0] - 0x70;
    *(s16 *)(cursor + 0xc) = viewBounds[1] - 0x60;
    *(s16 *)(cursor + 0xe) = viewBounds[2] - 0x90;
    *(s16 *)(cursor + 0x10) = viewBounds[3] - 0x70;
    y = cursor[0x12];
    goto ycond;
yb:
    x = cursor[0x13];
    goto xcond;
xb:
    if (MapCursor_IsTileSelectable(x, y) != 0) {
        cursor[6] = x;
        cursor[8] = y;
        return;
    }
    x = (u8)(x + 1);
xcond:
    if (x < cursor[0x14]) goto xb;
    y = (u8)(y + 1);
ycond:
    if (y < cursor[0x15]) goto yb;
}
