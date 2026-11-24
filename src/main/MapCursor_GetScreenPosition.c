#include "types.h"
typedef struct { u8 mode, bobCounter, panSpeed, suspended, enabled, wrapEnabled; u8 tileX; u8 f7; u8 tileY; u8 pad[15]; s32 (*moveCallback)(void); } D14;
extern D14 gMapCursorCoreState;
extern void Map_ProjectTileSurfacePosition(s16 *a, s16 *b, s16 *c, u32 tx, u32 ty);
extern void Map_GetViewPosition(s16 *x, s16 *y);
void MapCursor_GetScreenPosition(s16 *screenXOut, s16 *screenYOut) {
    s16 a, b, projectedZ, viewX, viewY;
    Map_ProjectTileSurfacePosition(&a, &b, &projectedZ, gMapCursorCoreState.tileX, gMapCursorCoreState.tileY);
    Map_GetViewPosition(&viewX, &viewY);
    a = a - viewX;
    b = b - viewY;
    if (screenXOut != 0) *screenXOut = a;
    if (screenYOut != 0) *screenYOut = b;
}
