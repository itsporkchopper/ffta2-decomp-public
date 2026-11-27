#include "types.h"
extern void Map_ProjectTileSurfacePositionUnadjustedDepth(s16 *x, s16 *y, s16 *z, s32 a, s32 b);
typedef struct { s16 x, y, z; } V;
void Map_CalculateTilePairViewOffset(s16 *out, s32 a, s32 b, s32 c, u8 d)
{
    V p;
    V q;
    s32 mx, my, sx, sy; s16 ox, oy;
    Map_ProjectTileSurfacePositionUnadjustedDepth(&p.x, &p.y, &p.z, a, b);
    Map_ProjectTileSurfacePositionUnadjustedDepth(&q.x, &q.y, &q.z, c, d);
    mx = (s16)(p.x + ((q.x - p.x) >> 1)); my = (s16)(p.y + ((q.y - p.y) >> 1)); sx = q.x - (s16)(mx - 0x80); sy = q.y - (s16)(my - 0x78); ox = mx - 0x80; oy = my - 0x78;
    if (sx < 0x20) ox = ox - (0x20 - sx);
    if (sy < 0x30) oy = oy - (0x30 - sy);
    if (sx > 0xe0) ox = ox - (0xe0 - sx);
    if (sy > 0xa0) oy = oy - (0xa0 - sy);
    out[0] = ox;
    out[1] = oy;
    out[2] = 0;
}
