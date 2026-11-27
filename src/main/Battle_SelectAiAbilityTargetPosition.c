#include "types.h"
typedef struct { u8 pad[0x20]; u32 candidateFlags; } AiActionCandidateFlagsView;
extern u32 *Battle_GetCurrentAiActionList(u32 aiRuntime);
extern AiActionCandidateFlagsView *Battle_FindAiAbilityUnitRecordInList(u32 *actionList, s32 abilityId, s32 targetUnitId);
extern s32 Battle_BuildAiAbilityTargetPositionCandidates(u8 *aiRuntime, s32 abilityId, s32 targetUnitId, s32 movementSearchLimit);
extern void Battle_SortAiPositionCandidates(u8 *aiRuntime, s32 primarySortMode, s32 secondarySortMode);
extern u8 *Battle_GetAiPositionCandidate(u8 *aiRuntime, s32 candidateIndex);
extern s32 Ability_SkipsTargetTileOccupantRequirement(s32 abilityId);
extern s32 Unit_FootprintContainsTile(u32 unitId, u32 originTileX, u32 originTileY, u32 tileX, u32 tileY);
extern u32 Unit_FindAtTile(u32 tileX, u32 tileY);
extern u32 Unit_GetBattleSlotProperty(u32 unitId, u32 propertyId);
extern s32 Battle_FindUnitReachableDestinationTowardTile(u8 *aiRuntime, u32 targetTileX, u32 targetTileY, u8 *destinationXOut, u8 *destinationYOut);
s32 Battle_SelectAiAbilityTargetPosition(u8 *aiRuntime, s32 abilityId, s32 targetUnitId, s32 primarySortMode, s32 secondarySortMode, u8 *targetTileOut, u8 *originTileOut, u8 *currentOriginTile, u8 *fallbackDestinationTile)
{
    s32 positionCandidateCount;
    u32 targetTileUnit;
    s32 positionCandidateIndex;
    u8 *positionCandidate;
    AiActionCandidateFlagsView *actionCandidate;
    u8 reachableDestinationX, reachableDestinationY;
    if (fallbackDestinationTile == 0 || (fallbackDestinationTile != 0 && *fallbackDestinationTile != 0xff)) {
        actionCandidate = Battle_FindAiAbilityUnitRecordInList(Battle_GetCurrentAiActionList((u32)aiRuntime), abilityId, targetUnitId);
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
    if (Unit_FootprintContainsTile(*(u32 *)aiRuntime, positionCandidate[0], positionCandidate[1], positionCandidate[2], positionCandidate[3]) != 0) goto L1;
    targetTileUnit = Unit_FindAtTile(positionCandidate[2], positionCandidate[3]);
    if (targetTileUnit == 0 || targetTileUnit == *(u32 *)aiRuntime) goto nx;
    if (Unit_FootprintContainsTile(targetTileUnit, Unit_GetBattleSlotProperty(targetTileUnit, 0x2e) & 0xff, Unit_GetBattleSlotProperty(targetTileUnit, 0x2f) & 0xff, positionCandidate[2], positionCandidate[3]) == 0) goto nx;
L1:
    if (currentOriginTile[0] == positionCandidate[0] && currentOriginTile[1] == positionCandidate[1]) {
        if (targetTileOut == 0) goto nx;
        if ((*(u32 *)(aiRuntime + 0x11008) & 1) == 0) goto nx;
        targetTileOut[0] = positionCandidate[2];
        targetTileOut[1] = positionCandidate[3];
        return 2;
    }
    if (Battle_FindUnitReachableDestinationTowardTile(aiRuntime, positionCandidate[0], positionCandidate[1], &reachableDestinationX, &reachableDestinationY) == 0) goto nx;
    if (positionCandidate[0] != reachableDestinationX || positionCandidate[1] != reachableDestinationY) {
        if (fallbackDestinationTile[0] == 0xff) {
            fallbackDestinationTile[0] = reachableDestinationX;
            fallbackDestinationTile[1] = reachableDestinationY;
        }
        if (targetTileOut == 0 || (*(u32 *)(aiRuntime + 0x11008) & 1) == 0) return -2;
        goto nx;
    }
    if (originTileOut != 0 && targetTileOut != 0 && (*(u32 *)(aiRuntime + 0x11008) & 1) && (*(u32 *)(aiRuntime + 0x11008) & 2)) {
        originTileOut[0] = positionCandidate[0];
        originTileOut[1] = positionCandidate[1];
        targetTileOut[0] = positionCandidate[2];
        targetTileOut[1] = positionCandidate[3];
        return 1;
    }
    if (originTileOut != 0 && (*(u32 *)(aiRuntime + 0x11008) & 2)) {
        if (fallbackDestinationTile[0] == 0xff) {
            fallbackDestinationTile[0] = reachableDestinationX;
            fallbackDestinationTile[1] = reachableDestinationY;
        }
    }
    if (targetTileOut == 0 || (*(u32 *)(aiRuntime + 0x11008) & 1) == 0) return -2;
nx:
    positionCandidateIndex++;
cd:
    if (positionCandidateIndex < positionCandidateCount) goto bd;
    return -1;
}
