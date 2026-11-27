#include "types.h"
extern BOOL Battle_GetFilteredUnitTileCentroid(s32 a, u8 *x, u8 *y);
extern s32 Dir_FromDelta(s32 a, s32 b);
extern s32 Rand_NextU16(void);
u32 Battle_GetDirectionToFilteredUnitCentroid(s32 a, s32 b, s32 c)
{
    u8 x, y;
    if (Battle_GetFilteredUnitTileCentroid(a, &x, &y) != 0)
        return Dir_FromDelta((s8)(x - b), (s8)(y - c));
    return (u8)(Rand_NextU16() % 4);
}
