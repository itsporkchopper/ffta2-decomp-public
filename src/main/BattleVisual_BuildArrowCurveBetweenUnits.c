#include "types.h"

extern void Unit_GetTilePosition(s32 a, u8 *p, u8 *q);
extern s32 BattleVisual_BuildArrowCurveBetweenTiles(s32 a, s32 b, u32 c, u32 d, u32 e, u32 f, u32 g, s32 h);

s32 BattleVisual_BuildArrowCurveBetweenUnits(s32 a, s32 b, s32 c, s32 d)
{
    u8 buf[4];
    u8 *p = buf;

    Unit_GetTilePosition(a, &p[1], &p[0]);
    Unit_GetTilePosition(b, &p[3], &p[2]);
    return BattleVisual_BuildArrowCurveBetweenTiles(a, b, p[1], p[0], p[3], p[2], c, d);
}
