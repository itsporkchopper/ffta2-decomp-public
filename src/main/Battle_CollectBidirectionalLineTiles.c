#include "types.h"
extern s32 Battle_CollectRayTilesWithinHeightDifference(u8 *out, s32 a, s32 x, s32 y, s8 dx, s8 dy, s32 range, s32 thr, s32 ang, s32 ua, s32 ub);
s32 Battle_CollectBidirectionalLineTiles(u8 *out, s32 a, s32 x, s32 y, s8 dx, s8 dy, s32 e, s32 f) {
    s32 n;
    n = Battle_CollectRayTilesWithinHeightDifference(out, a, (s8)x, (s8)y, dx, dy, e, f, -1, x, y);
    return n + Battle_CollectRayTilesWithinHeightDifference(out == 0 ? 0 : out + n * 2, a, (s8)x, (s8)y, -dx, -dy, e, f, -1, x, y);
}
