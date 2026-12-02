#include "battle_context.h"
#include "map_projection.h"

typedef struct { s32 x, y, z; } WorldVector;

extern void VEC_Subtract(WorldVector *firstVector, WorldVector *secondVector, WorldVector *differenceOut);
extern s32 VEC_Mag(WorldVector *vector);
extern s32 FX_Div(s32 numerator, s32 denominator);
extern void VEC_MultAdd(s32 k, WorldVector *scaledVector, WorldVector *baseVector, WorldVector *resultOut);
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_FindUnitAtTile(void *actorManager, s32 x, s32 z);
extern s32 Unit_PassesObserverHiddenStateFilter(s32 observerUnit, s32 unit);
extern u32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern s32 Unit_GetFootprintTiles(u8 *buf, s32 unit, u32 anchorTileX, u32 anchorTileY);
extern s32 Unit_UsesThreeByTwoFootprint(s32 unit);
extern s32 Unit_UsesThreeByThreeFootprint(s32 unit);
extern u32 Unit_GetProperty(s32 unit, s32 propertyId);
extern s32 VEC_Distance(WorldVector *firstVector, WorldVector *secondVector);
extern void Rect_Union(s32 *result, s32 *firstRect, s32 *secondRect);
extern s32 Unit_TestFlagSafe(s32 unit, s32 flagIndex);

static inline BOOL fl20(s32 unit)
{
    return (Unit_GetProperty(unit, 8) & 0x20) != 0;
}

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
s32 BattleVisual_TraceSegmentCollisions(s32 sourceUnit, s32 targetUnit, WorldVector *segmentStart, WorldVector *segmentEnd, WorldVector *hitPoint, s32 *hitUnit, s32 *g, s32 h)
{
    WorldVector samplePoint;
    WorldVector segmentDelta;
    WorldVector unitSurfacePoint;
    WorldVector flatSamplePoint;
    u8 footprintTiles[20];
    s32 footprintRect[4];
    s32 tileRect[4];
    s16 unitTileWorld[3];
    s16 footprintTileWorld[3];
    s32 step;
    s32 lim;
    u8 lastTileX;
    u8 lastTileZ;
    s32 segmentParameter;
    s32 bound;
    s32 tileUnit;
    s32 n;
    u8 x;
    u8 z;
    s32 i;
    s32 dist;

    VEC_Subtract(segmentEnd, segmentStart, &segmentDelta);
    n = FX_Div(VEC_Mag(&segmentDelta), 0x4000);
    if (n == 0) {
        step = 0x1000;
    } else {
        step = FX_Div(0x1000, n);
        if (step == 0) step = 1;
    }
    lastTileX = 0xff;
    lastTileZ = 0xff;
    tileUnit = 0;
    n = 0;
    segmentParameter = 0;
loop:
    if (segmentParameter > 0x1000) segmentParameter = 0x1000;
    VEC_MultAdd(segmentParameter, &segmentDelta, segmentStart, &samplePoint);
    x = ((samplePoint.x >> 12) / 32) & 0xff;
    z = ((samplePoint.z >> 12) / 32) & 0xff;
    if (lastTileX == x && lastTileZ == z) goto after;
    tileUnit = UnitActor_FindUnitAtTile(&Battle_GetContext()->actorManager, x, z);
    if (tileUnit == sourceUnit) tileUnit = 0;
    if (tileUnit != 0) {
        if (Unit_PassesObserverHiddenStateFilter(sourceUnit, tileUnit) == 0) tileUnit = 0;
    }
    lastTileX = x;
    lastTileZ = z;
    n = 0;
    if (tileUnit == 0) goto after;
    {
        u32 unitTileX, unitTileY;
        unitTileX = Unit_GetBattleSlotProperty(tileUnit, 0x2e);
        unitTileY = Unit_GetBattleSlotProperty(tileUnit, 0x2f);
        n = Unit_GetFootprintTiles(footprintTiles, tileUnit, unitTileX & 0xff, unitTileY & 0xff);
    }
    if (Unit_UsesThreeByTwoFootprint(tileUnit) != 0) {
        bound = 0x80000;
    } else if (Unit_UsesThreeByThreeFootprint(tileUnit) != 0) {
        bound = 0x80000;
        lim = 0x2c000;
    } else if (fl20(tileUnit)) {
        bound = 0x20000;
        lim = 0x10000;
    } else {
        bound = 0x30000;
        lim = 0xe000;
    }
    {
        u32 unitTileX, unitTileY;
        unitTileX = Unit_GetBattleSlotProperty(tileUnit, 0x2e);
        unitTileY = Unit_GetBattleSlotProperty(tileUnit, 0x2f);
        Map_GetTileSurfaceWorldPosition(&unitTileWorld[2], &unitTileWorld[1], &unitTileWorld[0], unitTileX & 0xff, unitTileY & 0xff);
    }
    bound += unitTileWorld[1] << 12;
    unitSurfacePoint.x = unitTileWorld[2] << 12;
    unitSurfacePoint.z = unitTileWorld[0] << 12;
    unitSurfacePoint.y = 0;
after:
    dist = Map_GetSurfaceHeightAtWorldPosition((s16)(samplePoint.x >> 12), (s16)(samplePoint.z >> 12));
    if (samplePoint.y <= dist << 12) {
        *hitUnit = 0;
        *hitPoint = samplePoint;
        return segmentParameter;
    }
    if (*g == 0) {
        if ((dist << 12) + 0x10000 > samplePoint.y) *g = 1;
    }
    if (n <= 1 || n >= 9) {
        if (tileUnit != 0 && bound > samplePoint.y) {
            flatSamplePoint = samplePoint;
            flatSamplePoint.y = 0;
            if (VEC_Distance(&flatSamplePoint, &unitSurfacePoint) >= lim) goto next;
            *hitUnit = tileUnit;
            if (fl20(tileUnit)) *hitUnit = 0;
            if (h != 0) {
                if (Unit_TestFlagSafe(tileUnit, 2) != 0) *hitUnit = 0;
            }
            *hitPoint = samplePoint;
            return segmentParameter;
        }
        if (*g != 0) goto next;
        if (tileUnit == 0 || tileUnit == targetUnit) goto next;
        if (bound + 0x10000 <= samplePoint.y) goto next;
        flatSamplePoint = samplePoint;
        flatSamplePoint.y = 0;
        if (VEC_Distance(&flatSamplePoint, &unitSurfacePoint) < lim + 0x4000) *g = 1;
        goto next;
    }
    Map_GetTileSurfaceWorldPosition(&footprintTileWorld[2], &footprintTileWorld[1], &footprintTileWorld[0], footprintTiles[0], footprintTiles[1]);
    footprintRect[1] = footprintTileWorld[2];
    footprintRect[0] = footprintTileWorld[2];
    footprintRect[3] = footprintTileWorld[0];
    footprintRect[2] = footprintTileWorld[0];
    i = 1;
    goto c1;
b1:
    Map_GetTileSurfaceWorldPosition(&footprintTileWorld[2], &footprintTileWorld[1], &footprintTileWorld[0], footprintTiles[i * 2], ((u8 (*)[2])(footprintTiles + 1))[i][0]);
    tileRect[1] = footprintTileWorld[2];
    tileRect[0] = footprintTileWorld[2];
    tileRect[3] = footprintTileWorld[0];
    tileRect[2] = footprintTileWorld[0];
    Rect_Union(footprintRect, footprintRect, tileRect);
    i++;
c1:
    if (i < n) goto b1;
    footprintRect[0] -= 0x10;
    footprintRect[1] += 0x10;
    footprintRect[2] -= 0x10;
    footprintRect[3] += 0x10;
    if (footprintRect[0] >= samplePoint.x >> 12) goto next;
    if (footprintRect[1] <= samplePoint.x >> 12) goto next;
    if (footprintRect[2] >= samplePoint.z >> 12) goto next;
    if (footprintRect[3] <= samplePoint.z >> 12) goto next;
    i = 1;
    goto c2;
b2:
    Map_GetTileSurfaceWorldPosition(&footprintTileWorld[2], &footprintTileWorld[1], &footprintTileWorld[0], footprintTiles[i * 2], ((u8 (*)[2])(footprintTiles + 1))[i][0]);
    i++;
c2:
    if (i < n) goto b2;
    if (bound > samplePoint.y) {
        *hitUnit = tileUnit;
        if (fl20(tileUnit)) *hitUnit = 0;
        if (h != 0) {
            if (Unit_TestFlagSafe(tileUnit, 2) != 0) *hitUnit = 0;
        }
        *hitPoint = samplePoint;
        return segmentParameter;
    }
    if (*g == 0) {
        if (tileUnit != 0 && tileUnit != targetUnit && bound + 0x10000 > samplePoint.y) *g = 1;
    }
next:
    if (segmentParameter < 0x1000) {
        segmentParameter += step;
        goto loop;
    }
    *hitUnit = targetUnit;
    if (fl20(targetUnit)) *hitUnit = 0;
    if (h != 0) {
        if (Unit_TestFlagSafe(targetUnit, 2) != 0) *hitUnit = 0;
    }
    *hitPoint = *segmentEnd;
    return 0x1000;
}
