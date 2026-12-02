#include "battle_action.h"
extern AiActionList *Battle_GetCurrentAiActionList(UnitAiRuntime *aiRuntime);
extern AiActionCandidate *Battle_FindAiAbilityUnitRecordInList(AiActionList *actionList, s32 abilityId, s32 targetUnitId);
extern s32 Battle_BuildAiAbilityTargetPositionCandidates(UnitAiRuntime *aiRuntime, s32 abilityId, s32 targetUnitId, s32 movementSearchLimit);
extern void Battle_SortAiPositionCandidates(UnitAiRuntime *aiRuntime, s32 primarySortMode, s32 secondarySortMode);
extern UnitAiPositionCandidate *Battle_GetAiPositionCandidate(UnitAiRuntime *aiRuntime, s32 candidateIndex);
extern s32 Ability_SkipsTargetTileOccupantRequirement(s32 abilityId);
extern s32 Unit_FootprintContainsTile(u32 unitId, u32 originTileX, u32 originTileY, u32 tileX, u32 tileY);
extern u32 Unit_FindAtTile(u32 tileX, u32 tileY);
extern u32 Unit_GetBattleSlotProperty(u32 unitId, u32 propertyId);
extern s32 Battle_FindUnitReachableDestinationTowardTile(UnitAiRuntime *aiRuntime, u32 targetTileX, u32 targetTileY, u8 *destinationXOut, u8 *destinationYOut);
s32 Battle_SelectAiAbilityTargetPosition(UnitAiRuntime *aiRuntime, s32 abilityId, s32 targetUnitId, s32 primarySortMode, s32 secondarySortMode, u8 *targetTileOut, u8 *originTileOut, u8 *currentOriginTile, u8 *fallbackDestinationTile)
{
    s32 positionCandidateCount;
    u32 targetTileUnit;
    s32 positionCandidateIndex;
    UnitAiPositionCandidate *positionCandidate;
    AiActionCandidate *actionCandidate;
    u8 reachableDestinationX, reachableDestinationY;
    if (fallbackDestinationTile == 0 || (fallbackDestinationTile != 0 && *fallbackDestinationTile != 0xff)) {
        actionCandidate = Battle_FindAiAbilityUnitRecordInList(Battle_GetCurrentAiActionList(aiRuntime), abilityId, targetUnitId);
        if (actionCandidate == 0) return -1;
        if (actionCandidate->candidateFlags & 0x40) return -1;
    }
    positionCandidateCount = Battle_BuildAiAbilityTargetPositionCandidates(aiRuntime, abilityId, targetUnitId, (s16)(originTileOut != 0 ? 0xff : 0));
    if (positionCandidateCount <= 0) return -1;
    Battle_SortAiPositionCandidates(aiRuntime, primarySortMode, secondarySortMode);
    positionCandidateIndex = 0;
    goto cd;
bd:
    positionCandidate = Battle_GetAiPositionCandidate(aiRuntime, positionCandidateIndex);
    if (Ability_SkipsTargetTileOccupantRequirement(abilityId) != 0) goto L1;
    if (Unit_FootprintContainsTile(aiRuntime->actingUnit, positionCandidate->originTileX, positionCandidate->originTileY, positionCandidate->targetTileX, positionCandidate->targetTileY) != 0) goto L1;
    targetTileUnit = Unit_FindAtTile(positionCandidate->targetTileX, positionCandidate->targetTileY);
    if (targetTileUnit == 0 || targetTileUnit == aiRuntime->actingUnit) goto nx;
    if (Unit_FootprintContainsTile(targetTileUnit, Unit_GetBattleSlotProperty(targetTileUnit, 0x2e) & 0xff, Unit_GetBattleSlotProperty(targetTileUnit, 0x2f) & 0xff, positionCandidate->targetTileX, positionCandidate->targetTileY) == 0) goto nx;
L1:
    if (currentOriginTile[0] == positionCandidate->originTileX && currentOriginTile[1] == positionCandidate->originTileY) {
        if (targetTileOut == 0) goto nx;
        if ((aiRuntime->controlFlags & UNIT_AI_CONTROL_TARGET_TILE) == 0) goto nx;
        targetTileOut[0] = positionCandidate->targetTileX;
        targetTileOut[1] = positionCandidate->targetTileY;
        return 2;
    }
    if (Battle_FindUnitReachableDestinationTowardTile(aiRuntime, positionCandidate->originTileX, positionCandidate->originTileY, &reachableDestinationX, &reachableDestinationY) == 0) goto nx;
    if (positionCandidate->originTileX != reachableDestinationX || positionCandidate->originTileY != reachableDestinationY) {
        if (fallbackDestinationTile[0] == 0xff) {
            fallbackDestinationTile[0] = reachableDestinationX;
            fallbackDestinationTile[1] = reachableDestinationY;
        }
        if (targetTileOut == 0 || (aiRuntime->controlFlags & UNIT_AI_CONTROL_TARGET_TILE) == 0) return -2;
        goto nx;
    }
    if (originTileOut != 0 && targetTileOut != 0 && (aiRuntime->controlFlags & UNIT_AI_CONTROL_TARGET_TILE) && (aiRuntime->controlFlags & UNIT_AI_CONTROL_MOVEMENT)) {
        originTileOut[0] = positionCandidate->originTileX;
        originTileOut[1] = positionCandidate->originTileY;
        targetTileOut[0] = positionCandidate->targetTileX;
        targetTileOut[1] = positionCandidate->targetTileY;
        return 1;
    }
    if (originTileOut != 0 && (aiRuntime->controlFlags & UNIT_AI_CONTROL_MOVEMENT)) {
        if (fallbackDestinationTile[0] == 0xff) {
            fallbackDestinationTile[0] = reachableDestinationX;
            fallbackDestinationTile[1] = reachableDestinationY;
        }
    }
    if (targetTileOut == 0 || (aiRuntime->controlFlags & UNIT_AI_CONTROL_TARGET_TILE) == 0) return -2;
nx:
    positionCandidateIndex++;
cd:
    if (positionCandidateIndex < positionCandidateCount) goto bd;
    return -1;
}
