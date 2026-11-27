#include "types.h"
extern s32 func_020901dc(s32, s32);
extern u32 Map_GetMaskedTileFlags(s32, s32);
BOOL Map_IsTileAllowedForHighlightBounds(s32 a, s32 b)
{
    if (func_020901dc(a, b) == 0) return 0;
    if ((Map_GetMaskedTileFlags(a, b) & 0xd) == 0) return 1;
    return 0;
}
