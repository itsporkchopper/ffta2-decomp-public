#ifndef FFTA2_BATTLE_ARROW_CURVE_H
#define FFTA2_BATTLE_ARROW_CURVE_H

#include "assert_size.h"
#include "types.h"

typedef struct {
    float x, y, z, w;
} BattleArrowCurvePoint;
SYSTEM_DATA_ASSERT_SIZE(BattleArrowCurvePoint, 0x10);

typedef struct {
    BattleArrowCurvePoint points[5];
    u8 pad50[0x10];
    float parameterLimit;
    float parameterStep;
    s32 pointCount;
} BattleArrowCurve;
SYSTEM_DATA_ASSERT_SIZE(BattleArrowCurve, 0x6c);

typedef struct {
    BattleArrowCurvePoint points[3];
    s16 hitPointX, hitPointY, hitPointZ;
    u8 pad36[2];
    s32 hitUnit;
    float parameterLimit;
    float parameterStep;
} BattleTileArcResult;
SYSTEM_DATA_ASSERT_SIZE(BattleTileArcResult, 0x44);

s32 BattleVisual_BuildTileToTileArc(s32 sourceUnit, s32 targetUnit,
    u32 sourceTileX, u32 sourceTileY, u8 targetTileX, u8 targetTileY, u8 rangeTiles,
    BattleTileArcResult *arcResultOut, s32 traceFlags);
s32 BattleVisual_TryBuildItemArcBetweenUnits(s32 sourceUnit, s32 targetUnit,
    s32 itemId, BattleTileArcResult *arcResultOut);
void BattleVisual_BuildArrowCurveBetweenTiles(s32 sourceUnit, s32 targetUnit,
    u32 startTileX, u32 startTileY, u8 endTileX, u8 endTileY, BattleArrowCurve *curve, s32 unused);
void BattleVisual_BuildArrowCurveBetweenUnits(s32 sourceUnit, s32 targetUnit,
    BattleArrowCurve *curve, s32 unused);

#endif
