#include "types.h"
extern s32 Map_IsTileCellValid(u32 a, u32 b);
extern u32 Map_GetMaskedTileFlags(u32 a, u32 b);
s32 MapCursor_IsTileSelectable(u32 a, u32 b) {
    u32 r;
    u32 x = a & 0xff;
    u32 y = b & 0xff;
    if (Map_IsTileCellValid(x, y) == 0) return 0;
    r = Map_GetMaskedTileFlags(x, y);
    if ((r & 8) || (r & 4)) return 0;
    return 1;
}
