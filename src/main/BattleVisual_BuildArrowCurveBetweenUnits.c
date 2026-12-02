#include "battle_arrow_curve.h"

extern void Unit_GetTilePosition(s32 unit, u8 *tileXOut, u8 *tileYOut);

void BattleVisual_BuildArrowCurveBetweenUnits(s32 firstUnit, s32 secondUnit, BattleArrowCurve *curveOut, s32 d)
{
    u8 tileCoordinates[4];
    u8 *p = tileCoordinates;

    Unit_GetTilePosition(firstUnit, &p[1], &p[0]);
    Unit_GetTilePosition(secondUnit, &p[3], &p[2]);
    BattleVisual_BuildArrowCurveBetweenTiles(firstUnit, secondUnit, p[1], p[0], p[3], p[2], curveOut, d);
}
