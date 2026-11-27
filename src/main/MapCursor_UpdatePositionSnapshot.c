#include "types.h"
extern u8 gMapCursorSnapshotTileX, data_021298d5, gMapCursorSnapshotTileY, gMapCursorPreviousTileY;
extern void MapCursor_GetTilePosition(s16 *a, s16 *b, s16 *c);
void MapCursor_UpdatePositionSnapshot(void) {
    s16 a, b, c;
    u8 x = gMapCursorSnapshotTileX;
    u8 y = gMapCursorSnapshotTileY;
    data_021298d5 = x;
    gMapCursorPreviousTileY = y;
    MapCursor_GetTilePosition(&a, &b, &c);
    gMapCursorSnapshotTileX = a;
    gMapCursorSnapshotTileY = c;
}
