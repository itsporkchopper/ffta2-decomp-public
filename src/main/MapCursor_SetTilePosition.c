#include "types.h"
typedef struct { u8 state, cnt, f2, f3, f4, f5; u8 x; u8 f7; u8 y; u8 pad[15]; s32 (*cb)(void); } D14;
extern D14 gMapCursorCoreState;
extern void Map_SetCursorTile(u32 a, u32 b);
void MapCursor_SetTilePosition(u32 a, u32 b) {
    gMapCursorCoreState.x = a;
    gMapCursorCoreState.y = b;
    Map_SetCursorTile(gMapCursorCoreState.x, b & 0xff);
}
