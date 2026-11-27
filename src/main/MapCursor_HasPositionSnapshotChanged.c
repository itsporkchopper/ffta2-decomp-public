#include "types.h"
extern u8 gMapCursorSnapshotTileX, data_021298d5, gMapCursorSnapshotTileY, gMapCursorPreviousTileY;
BOOL MapCursor_HasPositionSnapshotChanged(void) {
    if (gMapCursorSnapshotTileX != data_021298d5 || gMapCursorSnapshotTileY != gMapCursorPreviousTileY) return 1;
    return 0;
}
