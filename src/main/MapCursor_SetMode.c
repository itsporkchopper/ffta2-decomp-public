#include "types.h"
extern u8 gMapCursorCoreState[];
extern void Map_SetCursorTileDrawEnabled(s32 a);
void MapCursor_SetMode(u32 v) {
    gMapCursorCoreState[0] = v;
    if (v == 0 || v == 3) {
        Map_SetCursorTileDrawEnabled(0);
    } else {
        Map_SetCursorTileDrawEnabled(1);
    }
}
