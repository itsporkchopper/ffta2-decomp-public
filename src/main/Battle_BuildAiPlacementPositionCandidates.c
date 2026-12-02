#include "battle_action.h"

typedef struct { u8 x, y; } BytePair;

extern s32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern s32 Battle_CheckAbilityPlacementTile(u32 unit, u32 abilityId, u8 x, u8 y);
extern UnitAiGridCell *Battle_GetAiGridCellRecord(UnitAiRuntime *aiContext, u8 x, u8 y);
extern UnitAiPositionCandidate *Battle_AllocateAiPositionCandidate(UnitAiRuntime *aiContext);
extern u32 Rand_NextU32(u32 a);

#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 Battle_BuildAiPlacementPositionCandidates(UnitAiRuntime *aiContext, u32 abilityId, u32 targetUnit)
{
    UnitAiPositionCandidate *positionCandidate;
    UnitAiGridCell *gridCellRecord;
    u8 tileY;
    s32 i;
    u8 targetTileX;
    u8 targetTileY;
    s32 j;
    targetTileX = Unit_GetBattleSlotProperty(targetUnit, 0x2e);
    targetTileY = Unit_GetBattleSlotProperty(targetUnit, 0x2f);
    aiContext->positionCandidateCount = 0;
    j = 0;
    goto jc;
jb:
    tileY = j;
    i = 0;
    goto ic;
ib:
    {
        if (Battle_CheckAbilityPlacementTile(aiContext->actingUnit, abilityId, (u8)i, tileY) == 0) {
            goto next;
        }
        gridCellRecord = Battle_GetAiGridCellRecord(aiContext, (u8)i, tileY);
        positionCandidate = Battle_AllocateAiPositionCandidate(aiContext);
        if (positionCandidate == 0) {
            return aiContext->positionCandidateCount;
        }
        *(BytePair *)&positionCandidate->primaryInfluence = *(BytePair *)&gridCellRecord->primaryInfluence;
        *(BytePair *)&positionCandidate->score = *(BytePair *)&gridCellRecord->targetTileScore;
        positionCandidate->randomKey = Rand_NextU32(0);
        positionCandidate->originTileX = i;
        positionCandidate->originTileY = tileY;
        positionCandidate->targetTileX = targetTileX;
        positionCandidate->targetTileY = targetTileY;
        positionCandidate->score = 0xff - gridCellRecord->primaryInfluence;
    }
next:
    i++;
ic:
    if (i < aiContext->gridWidthTiles) goto ib;
    j++;
jc:
    if (j < aiContext->gridHeightTiles) goto jb;
    return aiContext->positionCandidateCount;
}
