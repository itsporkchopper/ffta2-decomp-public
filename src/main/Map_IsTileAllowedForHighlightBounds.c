#include "types.h"
extern s32 Map_IsTileCellValid(s32, s32);
extern u32 Map_GetMaskedTileFlags(s32, s32);
BOOL Map_IsTileAllowedForHighlightBounds(s32 a, s32 b)
{
    if (Map_IsTileCellValid(a, b) == 0) return 0;
    if ((Map_GetMaskedTileFlags(a, b) & 0xd) == 0) return 1;
    return 0;
}
