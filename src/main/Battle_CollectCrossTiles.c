#include "types.h"
extern s32 Battle_CollectBidirectionalLineTiles(u8 *out, s32 a, s32 x, s32 y, s32 dx, s32 dy, s32 e, s32 f);
s32 Battle_CollectCrossTiles(u8 *out, s32 a, s32 x, s32 y, s32 e, s32 f) {
    s32 n;
    n = Battle_CollectBidirectionalLineTiles(out, a, x, y, 1, 0, e, f);
    return n + Battle_CollectBidirectionalLineTiles(out == 0 ? 0 : out + n * 2, a, x, y, 0, 1, e, f);
}
