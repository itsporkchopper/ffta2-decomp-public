#include "types.h"
extern BOOL Battle_GetFilteredUnitTileCentroid(s32 wantUnitFlagsBit0Set, u8 *centroidTileXOut, u8 *centroidTileYOut);
extern s32 Dir_FromDelta(s32 deltaX, s32 deltaY);
extern s32 Rand_NextU16(void);
u32 Battle_GetDirectionToFilteredUnitCentroid(s32 wantUnitFlagsBit0Set, s32 originTileX, s32 originTileY)
{
    u8 centroidTileX, centroidTileY;
    if (Battle_GetFilteredUnitTileCentroid(wantUnitFlagsBit0Set, &centroidTileX, &centroidTileY) != 0)
        return Dir_FromDelta((s8)(centroidTileX - originTileX), (s8)(centroidTileY - originTileY));
    return (u8)(Rand_NextU16() % 4);
}
