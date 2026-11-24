#include "types.h"
typedef struct { u8 state, cnt, f2, f3, f4, f5; u8 x; u8 f7; u8 y; u8 pad[15]; s32 (*cb)(void); } D14;
extern D14 gMapCursorCoreState;
extern void Map_ProjectTileSurfacePosition(s16 *a, s16 *b, s16 *c, u32 tx, u32 ty);
extern void Map_GetViewPosition(s16 *x, s16 *y);
void MapCursor_GetScreenPosition(s16 *px, s16 *py) {
    s16 a, b, c, x, y;
    Map_ProjectTileSurfacePosition(&a, &b, &c, gMapCursorCoreState.x, gMapCursorCoreState.y);
    Map_GetViewPosition(&x, &y);
    a = a - x;
    b = b - y;
    if (px != 0) *px = a;
    if (py != 0) *py = b;
}
