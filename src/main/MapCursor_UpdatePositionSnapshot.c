#include "types.h"
extern u8 gMapCursorSnapshotTileX, gMapCursorPreviousTileXStorage, gMapCursorSnapshotTileY, gMapCursorPreviousTileY;
extern void MapCursor_GetTilePosition(s16 *a, s16 *b, s16 *c);
void MapCursor_UpdatePositionSnapshot(void) {
    s16 a, b, c;
    u8 x = gMapCursorSnapshotTileX;
    u8 y = gMapCursorSnapshotTileY;
    gMapCursorPreviousTileXStorage = x;
    gMapCursorPreviousTileY = y;
    MapCursor_GetTilePosition(&a, &b, &c);
    gMapCursorSnapshotTileX = a;
    gMapCursorSnapshotTileY = c;
}
