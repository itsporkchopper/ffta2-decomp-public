#include "script_vm_native.h"

extern ScriptVmNativeFunction ScriptBuiltin_RequestAiUnitMoveOrTurn;
extern ScriptVmNativeFunction ScriptBuiltin_QueueAiUnitTurn;
extern ScriptVmNativeFunction ScriptBuiltin_QueueAiAbilityAction;
extern ScriptVmNativeFunction ScriptBuiltin_ResetCurrentActionCommands;
extern ScriptVmNativeFunction ScriptBuiltin_GetListedAiUnit;
extern ScriptVmNativeFunction ScriptBuiltin_BuildFilteredSortedBattleUnits;
extern ScriptVmNativeFunction ScriptBuiltin_GetListedAiAbility;
extern ScriptVmNativeFunction ScriptBuiltin_BuildFilteredAiAbilityList;
extern ScriptVmNativeFunction ScriptBuiltin_SortAiAbilityList;
extern ScriptVmNativeFunction ScriptBuiltin_IsTileInAiAbilityTileList;
extern ScriptVmNativeFunction ScriptBuiltin_QueryUnitStatOrTileCoordinate;
extern ScriptVmNativeFunction ScriptBuiltin_GetSortedAiGridCoordinates;
extern ScriptVmNativeFunction ScriptBuiltin_SortAiGridIndices;
extern ScriptVmNativeFunction ScriptBuiltin_QueryAiGridCell;
extern ScriptVmNativeFunction ScriptBuiltin_BuildScoredAiTargetTileList;
extern ScriptVmNativeFunction ScriptBuiltin_BuildAiAbilityOriginTileList;
extern ScriptVmNativeFunction ScriptBuiltin_FindUnitDestinationTowardTile;
extern ScriptVmNativeFunction ScriptBuiltin_ClassifyAiTileReachability;
extern ScriptVmNativeFunction ScriptBuiltin_BuildAiActionCandidatesForUnits;
extern ScriptVmNativeFunction ScriptBuiltin_ScoreAndSortAiActionCandidates;
extern ScriptVmNativeFunction ScriptBuiltin_ReadAiActionCandidate;
extern ScriptVmNativeFunction ScriptBuiltin_SelectAiActionAbilityAndPosition;
extern ScriptVmNativeFunction ScriptBuiltin_FindReachableAiGridDestination;
extern ScriptVmNativeFunction ScriptBuiltin_SetAiCandidateFootprintRejection;
extern ScriptVmNativeFunction ScriptBuiltin_SetAiSecondAbilitySelectionEnabled;
extern ScriptVmNativeFunction ScriptBuiltin_SetAiWorkingTileCoordinates;
extern ScriptVmNativeFunction ScriptBuiltin_GetAiWorkingTileCoordinates;
extern ScriptVmNativeFunction ScriptBuiltin_SetAiWorkingUnit;
extern ScriptVmNativeFunction ScriptBuiltin_SelectPairedAiAbilitiesAndPositions;
extern ScriptVmNativeFunction ScriptBuiltin_TestAiTraversalBeyondFilteredUnit;
extern ScriptVmNativeFunction ScriptBuiltin_SelectAiAbilityTargetPosition;
extern ScriptVmNativeFunction ScriptBuiltin_FindAiAbilityByFilter;
extern ScriptVmNativeFunction ScriptBuiltin_SelectAiMapObjectFreeAbilityPosition;
extern ScriptVmNativeFunction ScriptBuiltin_GetDirectionFromDelta;
extern ScriptVmNativeFunction ScriptBuiltin_RemoveAiAbilityByKey;
extern ScriptVmNativeFunction ScriptBuiltin_CountAiAbilities;
extern ScriptVmNativeFunction ScriptBuiltin_CountUnflaggedPositionGroups;
extern ScriptVmNativeFunction ScriptBuiltin_FindUnoccupiedAiAbilityTile;
extern ScriptVmNativeFunction ScriptBuiltin_FindAiDestinationByUnitDistance;
extern ScriptVmNativeFunction ScriptBuiltin_PromoteAiActionCandidatesForUnit;
extern ScriptVmNativeFunction ScriptBuiltin_InvalidateAiActionCandidatesByFlags;
extern ScriptVmNativeFunction ScriptBuiltin_FindDestinationNearTile;
extern ScriptVmNativeFunction ScriptBuiltin_SelectAiActionForTargetUnit;
extern ScriptVmNativeFunction ScriptBuiltin_SetAiReferenceComparisonCommandModeEnabled;

const ScriptVmNativeEntry gBattleAiVmNativeDispatchTable[] = {
    { 0x500, ScriptBuiltin_RequestAiUnitMoveOrTurn },
    { 0x501, ScriptBuiltin_QueueAiUnitTurn },
    { 0x502, ScriptBuiltin_QueueAiAbilityAction },
    { 0x503, ScriptBuiltin_ResetCurrentActionCommands },
    { 0x510, ScriptBuiltin_GetListedAiUnit },
    { 0x511, ScriptBuiltin_BuildFilteredSortedBattleUnits },
    { 0x520, ScriptBuiltin_GetListedAiAbility },
    { 0x521, ScriptBuiltin_BuildFilteredAiAbilityList },
    { 0x522, ScriptBuiltin_SortAiAbilityList },
    { 0x523, ScriptBuiltin_IsTileInAiAbilityTileList },
    { 0x530, ScriptBuiltin_QueryUnitStatOrTileCoordinate },
    { 0x540, ScriptBuiltin_GetSortedAiGridCoordinates },
    { 0x541, ScriptBuiltin_SortAiGridIndices },
    { 0x542, ScriptBuiltin_QueryAiGridCell },
    { 0x543, ScriptBuiltin_BuildScoredAiTargetTileList },
    { 0x544, ScriptBuiltin_BuildAiAbilityOriginTileList },
    { 0x550, ScriptBuiltin_FindUnitDestinationTowardTile },
    { 0x551, ScriptBuiltin_ClassifyAiTileReachability },
    { 0x560, ScriptBuiltin_BuildAiActionCandidatesForUnits },
    { 0x561, ScriptBuiltin_ScoreAndSortAiActionCandidates },
    { 0x562, ScriptBuiltin_ReadAiActionCandidate },
    { 0x570, ScriptBuiltin_SelectAiActionAbilityAndPosition },
    { 0x572, ScriptBuiltin_FindReachableAiGridDestination },
    { 0x573, ScriptBuiltin_SetAiCandidateFootprintRejection },
    { 0x564, ScriptBuiltin_SetAiSecondAbilitySelectionEnabled },
    { 0x565, ScriptBuiltin_SetAiWorkingTileCoordinates },
    { 0x566, ScriptBuiltin_GetAiWorkingTileCoordinates },
    { 0x567, ScriptBuiltin_SetAiWorkingUnit },
    { 0x574, ScriptBuiltin_SelectPairedAiAbilitiesAndPositions },
    { 0x576, ScriptBuiltin_TestAiTraversalBeyondFilteredUnit },
    { 0x575, ScriptBuiltin_SelectAiAbilityTargetPosition },
    { 0x524, ScriptBuiltin_FindAiAbilityByFilter },
    { 0x577, ScriptBuiltin_SelectAiMapObjectFreeAbilityPosition },
    { 0x726, ScriptBuiltin_GetDirectionFromDelta },
    { 0x525, ScriptBuiltin_RemoveAiAbilityByKey },
    { 0x526, ScriptBuiltin_CountAiAbilities },
    { 0x527, ScriptBuiltin_CountUnflaggedPositionGroups },
    { 0x578, ScriptBuiltin_FindUnoccupiedAiAbilityTile },
    { 0x579, ScriptBuiltin_FindAiDestinationByUnitDistance },
    { 0x528, ScriptBuiltin_PromoteAiActionCandidatesForUnit },
    { 0x529, ScriptBuiltin_InvalidateAiActionCandidatesByFlags },
    { 0x57a, ScriptBuiltin_FindDestinationNearTile },
    { 0x57b, ScriptBuiltin_SelectAiActionForTargetUnit },
    { 0x568, ScriptBuiltin_SetAiReferenceComparisonCommandModeEnabled },
};
