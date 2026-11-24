#include "types.h"
typedef struct { u8 state, cnt, f2, f3, f4, f5; s8 x; u8 f7; s8 y; u8 pad[15]; s32 (*cb)(void); } D14;
extern D14 gMapCursorCoreState;
extern s32 func_02090250(u32 a, u32 b);
void MapCursor_GetTilePosition(s16 *px, s16 *pz, s16 *py) {
    D14 *d = &gMapCursorCoreState;
    if (px != 0) *px = d->x;
    if (py != 0) *py = d->y;
    if (pz == 0) return;
    *pz = func_02090250((u8)d->x, (u8)d->y);
}
