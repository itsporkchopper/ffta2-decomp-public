#include "types.h"
#include "unit.h"
extern void Map_GetTileDimensions(u8 *, u8 *);
extern u32 Unit_GetProperty(u32, u32);
extern s32 Battle_CountUnitMatches(u32, u32, u32, u32);
extern s32 Battle_BuildAdjacentUnitRelationScores(u8 *, u32);
extern void SaveData_UpdateTileFlagRectangle(u32, u32, u32, u32, u32, u32, u32);
static inline BOOL fl(u32 unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
void Battle_ApplyUnitAdjacencyTileFlags(u32 referenceUnit)
{
    struct { u8 mapHeightTiles; u8 mapWidthTiles; u8 relationScores[0xc0]; } l;
    u8 *relationScoreRecord;
    s32 relationScoreCount, i, baseTileFlagCode, matchingUnitCount;
    Map_GetTileDimensions(&l.mapWidthTiles, &l.mapHeightTiles);
    matchingUnitCount = Battle_CountUnitMatches((u8)(fl(referenceUnit) ? 2 : 5), 1, 0, 1);
    if (matchingUnitCount > 1) baseTileFlagCode = 9; else baseTileFlagCode = 10;
    relationScoreCount = Battle_BuildAdjacentUnitRelationScores(l.relationScores, referenceUnit);
    SaveData_UpdateTileFlagRectangle(2, 1, baseTileFlagCode, 0, 0, l.mapWidthTiles, l.mapHeightTiles);
    relationScoreRecord = l.relationScores;
    i = 0;
    goto cond;
body:
    SaveData_UpdateTileFlagRectangle(2, 0, 0, relationScoreRecord[0], relationScoreRecord[1], relationScoreRecord[0], relationScoreRecord[1]);
    SaveData_UpdateTileFlagRectangle(2, 1, relationScoreRecord[2], relationScoreRecord[0], relationScoreRecord[1], relationScoreRecord[0], relationScoreRecord[1]);
    i++;
    relationScoreRecord += 4;
cond:
    if (i < relationScoreCount) goto body;
}
