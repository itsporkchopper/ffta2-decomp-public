#include "types.h"
extern u8 gMapCursorSnapshotTileX, data_021298d5, gMapCursorSnapshotTileY, data_021298d4;
BOOL MapCursor_HasPositionSnapshotChanged(void) {
    if (gMapCursorSnapshotTileX != data_021298d5 || gMapCursorSnapshotTileY != data_021298d4) return 1;
    return 0;
}
