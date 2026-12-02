#include "battle_action.h"

extern s32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern s32 abs(s32 x);

s32 Battle_CompareAiTileCandidatesByMode(UnitAiPositionCandidate *leftCandidate, UnitAiPositionCandidate *rightCandidate, u32 mode, UnitAiRuntime *aiContext)
{
    switch (mode) {
    case 0:
        if (leftCandidate->primaryInfluence > rightCandidate->primaryInfluence) return -1;
        if (leftCandidate->primaryInfluence < rightCandidate->primaryInfluence) return 1;
        break;
    case 1:
        if (leftCandidate->primaryInfluence < rightCandidate->primaryInfluence) return -1;
        if (leftCandidate->primaryInfluence > rightCandidate->primaryInfluence) return 1;
        break;
    case 2:
        if (leftCandidate->secondaryInfluence > rightCandidate->secondaryInfluence) return -1;
        if (leftCandidate->secondaryInfluence < rightCandidate->secondaryInfluence) return 1;
        break;
    case 3:
        if (leftCandidate->secondaryInfluence < rightCandidate->secondaryInfluence) return -1;
        if (leftCandidate->secondaryInfluence > rightCandidate->secondaryInfluence) return 1;
        break;
    case 4: {
        s32 leftInfluenceDifference = leftCandidate->secondaryInfluence - leftCandidate->primaryInfluence;
        s32 rightInfluenceDifference = rightCandidate->secondaryInfluence - rightCandidate->primaryInfluence;
        if (leftInfluenceDifference > rightInfluenceDifference) return -1;
        if (leftInfluenceDifference < rightInfluenceDifference) return 1;
        break;
    }
    case 5: {
        s32 leftInfluenceDifference = leftCandidate->secondaryInfluence - leftCandidate->primaryInfluence;
        s32 rightInfluenceDifference = rightCandidate->secondaryInfluence - rightCandidate->primaryInfluence;
        if (leftInfluenceDifference < rightInfluenceDifference) return -1;
        if (leftInfluenceDifference > rightInfluenceDifference) return 1;
        break;
    }
    case 6:
        if (leftCandidate->score > rightCandidate->score) return -1;
        if (leftCandidate->score < rightCandidate->score) return 1;
        break;
    case 7:
        if (leftCandidate->score < rightCandidate->score) return -1;
        if (leftCandidate->score > rightCandidate->score) return 1;
        break;
    case 8: {
        s8 actingUnitTileX = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2e);
        s8 actingUnitTileY = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2f);
        s32 leftDistance = abs(actingUnitTileX - leftCandidate->originTileX) + abs(actingUnitTileY - leftCandidate->originTileY);
        s32 rightDistance = abs(actingUnitTileX - rightCandidate->originTileX) + abs(actingUnitTileY - rightCandidate->originTileY);
        if (leftDistance < rightDistance) return -1;
        if (leftDistance > rightDistance) return 1;
        break;
    }
    case 9: {
        s8 actingUnitTileX = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2e);
        s8 actingUnitTileY = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2f);
        s32 leftDistance = abs(actingUnitTileX - leftCandidate->originTileX) + abs(actingUnitTileY - leftCandidate->originTileY);
        s32 rightDistance = abs(actingUnitTileX - rightCandidate->originTileX) + abs(actingUnitTileY - rightCandidate->originTileY);
        if (leftDistance > rightDistance) return -1;
        if (leftDistance < rightDistance) return 1;
        break;
    }
    }
    return 0;
}
