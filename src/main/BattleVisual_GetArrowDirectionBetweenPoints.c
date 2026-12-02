#include "types.h"
extern u8 BattleVisual_GetArrowDirectionFromVector(s32, s32);
s8 BattleVisual_GetArrowDirectionBetweenPoints(s32 startX, s32 startZ, s32 endX, s32 endZ)
{
    return BattleVisual_GetArrowDirectionFromVector(
        (s32)(((u32)endX - (u32)startX) << 12),
        (s32)(((u32)endZ - (u32)startZ) << 12));
}
