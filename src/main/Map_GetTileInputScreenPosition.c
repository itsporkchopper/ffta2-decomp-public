#include "types.h"
extern void Map_ProjectTileSurfacePosition(s16 *, s16 *, s16 *, u8, u8);
extern void Map_GetViewPosition(s16 *, s16 *);
void Map_GetTileInputScreenPosition(u32 a, u32 b, s16 *c, s16 *d)
{
    s16 yc, ya, y8, y6, y4;
    Map_ProjectTileSurfacePosition(&yc, &ya, &y8, a, b);
    Map_GetViewPosition(&y6, &y4);
    yc = yc - y6;
    ya = ya - (y4 + 0x18);
    if (c != 0) *c = yc;
    if (d != 0) *d = ya;
}
