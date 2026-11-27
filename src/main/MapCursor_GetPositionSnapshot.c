#include "types.h"
extern u8 gMapCursorSnapshotTileX;
extern u8 gMapCursorSnapshotTileY;
void MapCursor_GetPositionSnapshot(u8 *a, u8 *b) {
    *a = gMapCursorSnapshotTileX;
    *b = gMapCursorSnapshotTileY;
}
