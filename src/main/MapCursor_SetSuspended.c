#include "types.h"
typedef struct { u8 state, cnt, f2, f3, f4, f5; s8 x; u8 f7; s8 y; u8 pad[15]; s32 (*cb)(void); } D14;
extern D14 gMapCursorCoreState;
extern void Map_SetCursorTileDrawEnabled(s32 a);
void MapCursor_SetSuspended(s32 v) {
    u32 f = (v != 0);
    gMapCursorCoreState.f3 = f;
    if ((f & 0xff) == 0) return;
    Map_SetCursorTileDrawEnabled(0);
}
