#include "types.h"

extern u32 EventScript_GetEntryDataHeaderValue(s32 c);
extern s32 Battle_FindUnitAtTile(u32 a, u32 b);
extern s32 Map_IsTileCellValid(u32 a, u32 b);
extern u32 Map_GetMaskedTileFlags(u32 a, u32 b);


s32 Battle_ReadAndValidatePlacementTile(s32 c, u8 *a, u8 *b)
{
    s32 v;
    u8 lo;
    u8 hi;
    u32 f;

    if (c < 4) {
        c = 4;
    } else if (c > 7) {
        c = 7;
    }
    v = (u16)EventScript_GetEntryDataHeaderValue(c);
    hi = (s32)v >> 8;
    lo = v;
    if (a != 0) {
        *a = lo;
    }
    if (b != 0) {
        *b = hi;
    }

    if (lo == 0xff || hi == 0xff) {
        return 0;
    }
    if (Battle_FindUnitAtTile(lo, hi) != 0) {
        return 0;
    }
    if (Map_IsTileCellValid(lo, hi) == 0) {
        return 0;
    }
    f = Map_GetMaskedTileFlags(lo, hi);
    if ((f & 8) != 0 || (f & 4) != 0 || (f & 2) != 0 || (f & 0x200) != 0) {
        return 0;
    }
    return 1;
}
