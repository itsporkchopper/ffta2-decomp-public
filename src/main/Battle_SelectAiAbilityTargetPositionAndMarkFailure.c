#include "types.h"
typedef struct { u8 pad[0x20]; u32 candidateFlags; } AiPositionSelectionCandidateFlagsPrefixView;
extern u32 *Battle_GetCurrentAiActionList(u32 aiContext);
extern AiPositionSelectionCandidateFlagsPrefixView *Battle_FindAiAbilityUnitRecordInList(u32 *actionList, s32 abilityId, s32 targetUnit);
extern s32 Battle_SelectAiAbilityTargetPosition(u32 aiContext, s32 abilityId, s32 targetUnit, s32 primarySortMode, s32 secondarySortMode, u8 *targetTileOut, u8 *originTileOut, u8 *currentOriginTile, u8 *fallbackDestinationTile);
s32 Battle_SelectAiAbilityTargetPositionAndMarkFailure(u32 aiContext, s32 abilityId, s32 targetUnit, s32 primarySortMode, s32 secondarySortMode, u8 *targetTileOut, u8 *originTileOut, u8 *currentOriginTile, u8 *fallbackDestinationTile)
{
    s32 selectionResult = Battle_SelectAiAbilityTargetPosition(aiContext, abilityId, targetUnit, primarySortMode, secondarySortMode, targetTileOut, originTileOut, currentOriginTile, fallbackDestinationTile);
    AiPositionSelectionCandidateFlagsPrefixView *actionCandidate;
    if (selectionResult <= 0) {
        actionCandidate = Battle_FindAiAbilityUnitRecordInList(Battle_GetCurrentAiActionList(aiContext), abilityId, targetUnit);
        if (actionCandidate != 0) actionCandidate->candidateFlags |= 0x40;
    }
    return selectionResult;
}
