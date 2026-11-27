#include "types.h"
extern s8 BattleVisual_GetArrowDirectionBetweenPoints(s32, s32, s32, s32);
s8 BattleVisual_GetArrowDirectionBetweenTiles(s32 a, s32 b, s32 c, s32 d)
{
    return BattleVisual_GetArrowDirectionBetweenPoints((s16)(a * 32 + 16), (s16)(b * 32 + 16), (s16)(c * 32 + 16), (s16)(d * 32 + 16));
}
