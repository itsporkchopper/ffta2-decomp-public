#include "types.h"
extern u8 BattleVisual_GetArrowDirectionFromVector(s32, s32);
s8 BattleVisual_GetArrowDirectionBetweenPoints(s32 a, s32 b, s32 c, s32 d)
{
    return BattleVisual_GetArrowDirectionFromVector((c - a) << 12, (d - b) << 12);
}
