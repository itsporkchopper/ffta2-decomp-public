#include "types.h"

extern u8 gMapCursorSnapshotTileX, gMapCursorPreviousTileXStorage, gMapCursorSnapshotTileY, gMapCursorPreviousTileY;
extern void MapCursor_GetTilePosition(s16 *tileXOut, s16 *tileHeightOut, s16 *tileYOut);
void MapCursor_UpdatePositionSnapshot(void) {
    s16 tileX, b, tileY;
    u8 x = gMapCursorSnapshotTileX;
    u8 y = gMapCursorSnapshotTileY;
    gMapCursorPreviousTileXStorage = x;
    gMapCursorPreviousTileY = y;
    MapCursor_GetTilePosition(&tileX, &b, &tileY);
    gMapCursorSnapshotTileX = tileX;
    gMapCursorSnapshotTileY = tileY;
}

BOOL MapCursor_HasPositionSnapshotChanged(void) {
    if (gMapCursorSnapshotTileX != gMapCursorPreviousTileXStorage || gMapCursorSnapshotTileY != gMapCursorPreviousTileY) return 1;
    return 0;
}

extern u8 gMapCursorSnapshotTileX;
extern u8 gMapCursorSnapshotTileY;
void MapCursor_GetPositionSnapshot(u8 *outTileX, u8 *outTileY) {
    *outTileX = gMapCursorSnapshotTileX;
    *outTileY = gMapCursorSnapshotTileY;
}
