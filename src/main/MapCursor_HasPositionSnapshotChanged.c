#include "types.h"
extern u8 gMapCursorSnapshotTileX, gMapCursorPreviousTileXStorage, gMapCursorSnapshotTileY, gMapCursorPreviousTileY;
BOOL MapCursor_HasPositionSnapshotChanged(void) {
    if (gMapCursorSnapshotTileX != gMapCursorPreviousTileXStorage || gMapCursorSnapshotTileY != gMapCursorPreviousTileY) return 1;
    return 0;
}
