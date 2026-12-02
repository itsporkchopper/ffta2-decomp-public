#include "battle_action.h"
extern AiActionList *Battle_GetCurrentAiActionList(UnitAiRuntime *aiContext);
extern AiActionCandidate *Battle_FindAiAbilityUnitRecordInList(AiActionList *actionList, s32 abilityId, s32 targetUnit);
extern s32 Battle_SelectAiAbilityTargetPosition(UnitAiRuntime *aiContext, s32 abilityId, s32 targetUnit, s32 primarySortMode, s32 secondarySortMode, u8 *targetTileOut, u8 *originTileOut, u8 *currentOriginTile, u8 *fallbackDestinationTile);
s32 Battle_SelectAiAbilityTargetPositionAndMarkFailure(UnitAiRuntime *aiContext, s32 abilityId, s32 targetUnit, s32 primarySortMode, s32 secondarySortMode, u8 *targetTileOut, u8 *originTileOut, u8 *currentOriginTile, u8 *fallbackDestinationTile)
{
    s32 selectionResult = Battle_SelectAiAbilityTargetPosition(aiContext, abilityId, targetUnit, primarySortMode, secondarySortMode, targetTileOut, originTileOut, currentOriginTile, fallbackDestinationTile);
    AiActionCandidate *actionCandidate;
    if (selectionResult <= 0) {
        actionCandidate = Battle_FindAiAbilityUnitRecordInList(Battle_GetCurrentAiActionList(aiContext), abilityId, targetUnit);
        if (actionCandidate != 0) actionCandidate->candidateFlags |= 0x40;
    }
    return selectionResult;
}
