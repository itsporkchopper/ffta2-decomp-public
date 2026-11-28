#include "script_vm_native.h"

extern ScriptVmNativeFunction ScriptBuiltin_RunUnitCommandLoop;
extern ScriptVmNativeFunction ScriptBuiltin_GetFirstOrderedUnit;
extern ScriptVmNativeFunction ScriptBuiltin_ReturnOne;
extern ScriptVmNativeFunction ScriptBuiltin_GetMapCursorTilePosition;
extern ScriptVmNativeFunction ScriptBuiltin_SetMapCursorTilePosition;
extern ScriptVmNativeFunction ScriptBuiltin_SetMapCursorModeFromBoolean;
extern ScriptVmNativeFunction ScriptBuiltin_FindUnitAtTile;
extern ScriptVmNativeFunction ScriptBuiltin_FindUnitAtTileExcept;
extern ScriptVmNativeFunction ScriptBuiltin_MoveUnitOneAxisStep;
extern ScriptVmNativeFunction ScriptBuiltin_QueueStateAnimationAndWait;
extern ScriptVmNativeFunction ScriptBuiltin_EnsureUnitTileSearchRequest;
extern ScriptVmNativeFunction ScriptBuiltin_RefreshUnitStripAndResumeAnimations;
extern ScriptVmNativeFunction ScriptBuiltin_ReleaseUnitTileSearchRequest;
extern ScriptVmNativeFunction ScriptBuiltin_Op10AReturnTwo;
extern ScriptVmNativeFunction ScriptBuiltin_ClearTileHighlights;
extern ScriptVmNativeFunction ScriptBuiltin_MoveUnitAlongTileSearchPath;
extern ScriptVmNativeFunction ScriptBuiltin_IsUnitTileSearchDestinationAllowed;
extern ScriptVmNativeFunction ScriptBuiltin_SyncPlacementAndStateAnimation;
extern ScriptVmNativeFunction ScriptBuiltin_ApplyUnitActorDirectionAndPlacement;
extern ScriptVmNativeFunction ScriptBuiltin_ResetCommandsAndRebuildUnitOrder;
extern ScriptVmNativeFunction ScriptBuiltin_MoveCameraToUnitAndWait;
extern ScriptVmNativeFunction ScriptBuiltin_RunUnitMovementSelectionAndInteractions;
extern ScriptVmNativeFunction ScriptBuiltin_SubtractUnitReadiness;
extern ScriptVmNativeFunction ScriptBuiltin_InitializeBattleOrderStripAndWait;
extern ScriptVmNativeFunction ScriptBuiltin_SelectUnitWindowAndTrackUnit;
extern ScriptVmNativeFunction ScriptBuiltin_Yield;
extern ScriptVmNativeFunction ScriptBuiltin_SetUnitSelectionEnabled;
extern ScriptVmNativeFunction ScriptBuiltin_SetUnitStripScrollingEnabled;
extern ScriptVmNativeFunction ScriptBuiltin_SyncUnitPlacementAndAdjustReadinessCost;
extern ScriptVmNativeFunction ScriptBuiltin_ClearUnitWindowSelection;
extern ScriptVmNativeFunction ScriptBuiltin_ProcessSceneActionWithStatusChecks;
extern ScriptVmNativeFunction ScriptBuiltin_RunEventQueueAndWaitForSceneRequest;
extern ScriptVmNativeFunction ScriptBuiltin_IsUnitEligibleForCommandLoopSelection;
extern ScriptVmNativeFunction ScriptBuiltin_PreviewUnitMovementRange;
extern ScriptVmNativeFunction ScriptBuiltin_SelectUnitDirection;
extern ScriptVmNativeFunction ScriptBuiltin_IsSceneModeNotNine;
extern ScriptVmNativeFunction ScriptBuiltin_IsSceneModeTwo;
extern ScriptVmNativeFunction ScriptBuiltin_RequestUnitStripVisibilityAndWait;
extern ScriptVmNativeFunction ScriptBuiltin_ScrollUnitStripFromPadMasks;
extern ScriptVmNativeFunction ScriptBuiltin_GetMenuSelectedUnit;
extern ScriptVmNativeFunction ScriptBuiltin_PlaceOrRepositionUnit;
extern ScriptVmNativeFunction ScriptBuiltin_FadeOutAndRemoveUnit;
extern ScriptVmNativeFunction ScriptBuiltin_HasUnitActor;
extern ScriptVmNativeFunction ScriptBuiltin_SelectUnitWindow;
extern ScriptVmNativeFunction ScriptBuiltin_RequestUnitStripSelection;
extern ScriptVmNativeFunction ScriptBuiltin_Op133ReturnTwo;
extern ScriptVmNativeFunction ScriptBuiltin_Op134SetResultZero;
extern ScriptVmNativeFunction ScriptBuiltin_Op135ReturnTwo;
extern ScriptVmNativeFunction ScriptBuiltin_Op136SetResultZero;
extern ScriptVmNativeFunction ScriptBuiltin_Op137ReturnTwo;
extern ScriptVmNativeFunction ScriptBuiltin_HasRecordedNonzeroBattleScriptReturn;
extern ScriptVmNativeFunction ScriptBuiltin_RunUnitPresentationAndWait;
extern ScriptVmNativeFunction ScriptBuiltin_GetEntryUnitPlacementLimit;
extern ScriptVmNativeFunction ScriptBuiltin_CountUnitMatchesWithFixedFilter;
extern ScriptVmNativeFunction ScriptBuiltin_TryGetEntryPlacementTile;
extern ScriptVmNativeFunction ScriptBuiltin_SetTileHighlightCode;
extern ScriptVmNativeFunction ScriptBuiltin_GetEntryPlacementDirection;
extern ScriptVmNativeFunction ScriptBuiltin_GetEntryPlacementTileCount;
extern ScriptVmNativeFunction ScriptBuiltin_RunDismissibleMessagePrompt;
extern ScriptVmNativeFunction ScriptBuiltin_SetResultZeroOpcode143;
extern ScriptVmNativeFunction ScriptBuiltin_SetResultOneOpcode144;
extern ScriptVmNativeFunction ScriptBuiltin_GetSceneUnitNameSourceCode;
extern ScriptVmNativeFunction ScriptBuiltin_CreateTwoNumberWindow;
extern ScriptVmNativeFunction ScriptBuiltin_HideNumberPair;
extern ScriptVmNativeFunction ScriptBuiltin_SetFirstNumberPairValue;
extern ScriptVmNativeFunction ScriptBuiltin_QueryNumberPairLifecycleCode;
extern ScriptVmNativeFunction ScriptBuiltin_GetUnitSelectionListEntry;
extern ScriptVmNativeFunction BattleScriptNative_MoveUnitActorToTile;
extern ScriptVmNativeFunction ScriptBuiltin_ShowTextPanelBlocking;
extern ScriptVmNativeFunction ScriptBuiltin_AssignTextPanelMessageBlocking;
extern ScriptVmNativeFunction ScriptBuiltin_HideTextPanel;
extern ScriptVmNativeFunction ScriptBuiltin_HideTextPanelGroups;
extern ScriptVmNativeFunction ScriptBuiltin_QueryTextPanelOrMapCursorTouchState;
extern ScriptVmNativeFunction ScriptBuiltin_RequestStatusIconVisibility;
extern ScriptVmNativeFunction ScriptBuiltin_Op155SetResultZero;
extern ScriptVmNativeFunction ScriptBuiltin_QueryMovementTileInteractionStatus;
extern ScriptVmNativeFunction ScriptBuiltin_SetCurrentUnit;
extern ScriptVmNativeFunction ScriptBuiltin_RecordUnitTurnStart;
extern ScriptVmNativeFunction ScriptBuiltin_RunUnitActionCommand;
extern ScriptVmNativeFunction ScriptBuiltin_SetPresentationContextActive;
extern ScriptVmNativeFunction ScriptBuiltin_ClearUnitBattleScriptExtraArgument;
extern ScriptVmNativeFunction ScriptBuiltin_RunUnitBattleScript;
extern ScriptVmNativeFunction ScriptBuiltin_FindAdjacentGeneratedReplacementTarget;
extern ScriptVmNativeFunction ScriptBuiltin_SetPrimaryTextArgumentOpcode15F;
extern ScriptVmNativeFunction ScriptBuiltin_GetReplacementStockRecordId;
extern ScriptVmNativeFunction ScriptBuiltin_SetPrimaryTextArgumentOpcode162;
extern ScriptVmNativeFunction ScriptBuiltin_SetTextPanelNormalBrightness;
extern ScriptVmNativeFunction ScriptBuiltin_OpenPartyMenuForUnit;
extern ScriptVmNativeFunction ScriptBuiltin_IsPartyMenuTaskAbsent;
extern ScriptVmNativeFunction ScriptBuiltin_ApplyUnitAdjacencyTileFlags;
extern ScriptVmNativeFunction ScriptBuiltin_ClearUnitAdjacencyTileFlags;
extern ScriptVmNativeFunction ScriptBuiltin_SetCursorHeightWindowEnabled;
extern ScriptVmNativeFunction ScriptBuiltin_GetUiActivityMask;
extern ScriptVmNativeFunction ScriptBuiltin_CallSpCalcEntry;
extern ScriptVmNativeFunction ScriptBuiltin_Op16BSetResultZero;
extern ScriptVmNativeFunction ScriptBuiltin_Op16CReturnTwo;
extern ScriptVmNativeFunction ScriptBuiltin_TryShowUnitMessageAndWait;
extern ScriptVmNativeFunction ScriptBuiltin_SetMapCursorModeReturningPrevious;
extern ScriptVmNativeFunction ScriptBuiltin_IsSceneModeTwelve;
extern ScriptVmNativeFunction ScriptBuiltin_Op170ReturnTwo;
extern ScriptVmNativeFunction ScriptBuiltin_SelectUnitAboveOrderLeaderWhenNonzero;
extern ScriptVmNativeFunction ScriptBuiltin_RunSceneMenu;
extern ScriptVmNativeFunction ScriptBuiltin_WaitForTextPanelInactive;
extern ScriptVmNativeFunction ScriptBuiltin_PreparePartyMenuUnitAndYieldForever;
extern ScriptVmNativeFunction ScriptBuiltin_CountUnitsForCurrentFilter;
extern ScriptVmNativeFunction ScriptBuiltin_RefreshUnitStatusIconSelection;
extern ScriptVmNativeFunction ScriptBuiltin_GetSceneResumeFlag;
extern ScriptVmNativeFunction ScriptBuiltin_HasPendingCurrentUnitSet;
extern ScriptVmNativeFunction ScriptBuiltin_ClearPendingCurrentUnitSet;
extern ScriptVmNativeFunction ScriptBuiltin_ApplySavedSelectorTileCodeTwelve;
extern ScriptVmNativeFunction ScriptBuiltin_ResetSceneModeToZero;
extern ScriptVmNativeFunction ScriptBuiltin_ApplyClanPubEntrySlotAssociations;
extern ScriptVmNativeFunction ScriptBuiltin_IsUnitSelectionIdle;
extern ScriptVmNativeFunction ScriptBuiltin_WaitForClanPubEntrySelectionAndCopySlots;
extern ScriptVmNativeFunction ScriptBuiltin_GetClanPubSelectedEntryIndicatorCount;
extern ScriptVmNativeFunction ScriptBuiltin_InitializeEntrySlotWorkBuffer;
extern ScriptVmNativeFunction ScriptBuiltin_FreeEntrySlotWorkBuffer;
extern ScriptVmNativeFunction ScriptBuiltin_BeginUnitStripExitBlocking;
extern ScriptVmNativeFunction ScriptBuiltin_GetWorkingEntrySlot;
extern ScriptVmNativeFunction ScriptBuiltin_ReplaceWorkingEntrySlotUnits;
extern ScriptVmNativeFunction ScriptBuiltin_IsSpriteResourceRequestListEmpty;
extern ScriptVmNativeFunction ScriptBuiltin_ReplaceWorkingEntrySlot;
extern ScriptVmNativeFunction ScriptBuiltin_ClearSavedSelectorAssociations;
extern ScriptVmNativeFunction ScriptBuiltin_ApplyWorkingEntryAnimations;
extern ScriptVmNativeFunction ScriptBuiltin_ApplyWorkingEntrySlots;
extern ScriptVmNativeFunction ScriptBuiltin_GetEntrySlotFromFormationPosition;
extern ScriptVmNativeFunction ScriptBuiltin_UsesAutomaticUnitCommandInput;
extern ScriptVmNativeFunction ScriptBuiltin_RunMessagePromptUntilClosed;
extern ScriptVmNativeFunction ScriptBuiltin_CountWorkingEntrySlots;
extern ScriptVmNativeFunction ScriptBuiltin_SyncWorkingEntrySlotsFromClanPub;
extern ScriptVmNativeFunction ScriptBuiltin_GetEntrySlotFormationPosition;
extern ScriptVmNativeFunction ScriptBuiltin_ProcessUnitHideAndRemovalSequence;
extern ScriptVmNativeFunction ScriptBuiltin_SetUnitStripEntryFlag;
extern ScriptVmNativeFunction ScriptBuiltin_GetNextUnmarkedUnitStripUnit;
extern ScriptVmNativeFunction ScriptBuiltin_TryProcessUnitTileInteractions;
extern ScriptVmNativeFunction ScriptBuiltin_IsSceneModeSixteen;
extern ScriptVmNativeFunction ScriptBuiltin_ResolveAndPresentUnitAction;
extern ScriptVmNativeFunction ScriptBuiltin_ShowSegmentedTextPanelBlocking;

const ScriptVmNativeEntry gBattleScriptBuiltinDispatchTable[] = {
    { 0x100, ScriptBuiltin_RunUnitCommandLoop },
    { 0x101, ScriptBuiltin_GetFirstOrderedUnit },
    { 0x102, ScriptBuiltin_ReturnOne },
    { 0x103, ScriptBuiltin_GetMapCursorTilePosition },
    { 0x140, ScriptBuiltin_SetMapCursorTilePosition },
    { 0x104, ScriptBuiltin_SetMapCursorModeFromBoolean },
    { 0x105, ScriptBuiltin_FindUnitAtTile },
    { 0x141, ScriptBuiltin_FindUnitAtTileExcept },
    { 0x106, ScriptBuiltin_MoveUnitOneAxisStep },
    { 0x107, ScriptBuiltin_QueueStateAnimationAndWait },
    { 0x108, ScriptBuiltin_EnsureUnitTileSearchRequest },
    { 0x14b, ScriptBuiltin_RefreshUnitStripAndResumeAnimations },
    { 0x109, ScriptBuiltin_ReleaseUnitTileSearchRequest },
    { 0x10a, ScriptBuiltin_Op10AReturnTwo },
    { 0x10b, ScriptBuiltin_ClearTileHighlights },
    { 0x10c, ScriptBuiltin_MoveUnitAlongTileSearchPath },
    { 0x10d, ScriptBuiltin_IsUnitTileSearchDestinationAllowed },
    { 0x161, ScriptBuiltin_SyncPlacementAndStateAnimation },
    { 0x10e, ScriptBuiltin_ApplyUnitActorDirectionAndPlacement },
    { 0x10f, ScriptBuiltin_ResetCommandsAndRebuildUnitOrder },
    { 0x110, ScriptBuiltin_MoveCameraToUnitAndWait },
    { 0x111, ScriptBuiltin_RunUnitMovementSelectionAndInteractions },
    { 0x112, ScriptBuiltin_SubtractUnitReadiness },
    { 0x113, ScriptBuiltin_InitializeBattleOrderStripAndWait },
    { 0x114, ScriptBuiltin_SelectUnitWindowAndTrackUnit },
    { 0x115, ScriptBuiltin_Yield },
    { 0x116, ScriptBuiltin_SetUnitSelectionEnabled },
    { 0x153, ScriptBuiltin_SetUnitStripScrollingEnabled },
    { 0x117, ScriptBuiltin_SyncUnitPlacementAndAdjustReadinessCost },
    { 0x118, ScriptBuiltin_ClearUnitWindowSelection },
    { 0x119, ScriptBuiltin_ProcessSceneActionWithStatusChecks },
    { 0x120, ScriptBuiltin_RunEventQueueAndWaitForSceneRequest },
    { 0x121, ScriptBuiltin_IsUnitEligibleForCommandLoopSelection },
    { 0x122, ScriptBuiltin_PreviewUnitMovementRange },
    { 0x123, ScriptBuiltin_SelectUnitDirection },
    { 0x139, ScriptBuiltin_IsSceneModeNotNine },
    { 0x124, ScriptBuiltin_IsSceneModeTwo },
    { 0x125, ScriptBuiltin_RequestUnitStripVisibilityAndWait },
    { 0x126, ScriptBuiltin_ScrollUnitStripFromPadMasks },
    { 0x127, ScriptBuiltin_GetMenuSelectedUnit },
    { 0x128, ScriptBuiltin_PlaceOrRepositionUnit },
    { 0x129, ScriptBuiltin_FadeOutAndRemoveUnit },
    { 0x130, ScriptBuiltin_HasUnitActor },
    { 0x131, ScriptBuiltin_SelectUnitWindow },
    { 0x132, ScriptBuiltin_RequestUnitStripSelection },
    { 0x133, ScriptBuiltin_Op133ReturnTwo },
    { 0x134, ScriptBuiltin_Op134SetResultZero },
    { 0x135, ScriptBuiltin_Op135ReturnTwo },
    { 0x136, ScriptBuiltin_Op136SetResultZero },
    { 0x137, ScriptBuiltin_Op137ReturnTwo },
    { 0x138, ScriptBuiltin_HasRecordedNonzeroBattleScriptReturn },
    { 0x159, ScriptBuiltin_RunUnitPresentationAndWait },
    { 0x13a, ScriptBuiltin_GetEntryUnitPlacementLimit },
    { 0x13b, ScriptBuiltin_CountUnitMatchesWithFixedFilter },
    { 0x13c, ScriptBuiltin_TryGetEntryPlacementTile },
    { 0x13d, ScriptBuiltin_SetTileHighlightCode },
    { 0x13e, ScriptBuiltin_GetEntryPlacementDirection },
    { 0x13f, ScriptBuiltin_GetEntryPlacementTileCount },
    { 0x142, ScriptBuiltin_RunDismissibleMessagePrompt },
    { 0x143, ScriptBuiltin_SetResultZeroOpcode143 },
    { 0x144, ScriptBuiltin_SetResultOneOpcode144 },
    { 0x145, ScriptBuiltin_GetSceneUnitNameSourceCode },
    { 0x146, ScriptBuiltin_CreateTwoNumberWindow },
    { 0x147, ScriptBuiltin_HideNumberPair },
    { 0x148, ScriptBuiltin_SetFirstNumberPairValue },
    { 0x149, ScriptBuiltin_QueryNumberPairLifecycleCode },
    { 0x14a, ScriptBuiltin_GetUnitSelectionListEntry },
    { 0x14c, BattleScriptNative_MoveUnitActorToTile },
    { 0x14d, ScriptBuiltin_ShowTextPanelBlocking },
    { 0x14f, ScriptBuiltin_AssignTextPanelMessageBlocking },
    { 0x150, ScriptBuiltin_HideTextPanel },
    { 0x151, ScriptBuiltin_HideTextPanelGroups },
    { 0x152, ScriptBuiltin_QueryTextPanelOrMapCursorTouchState },
    { 0x154, ScriptBuiltin_RequestStatusIconVisibility },
    { 0x155, ScriptBuiltin_Op155SetResultZero },
    { 0x156, ScriptBuiltin_QueryMovementTileInteractionStatus },
    { 0x157, ScriptBuiltin_SetCurrentUnit },
    { 0x158, ScriptBuiltin_RecordUnitTurnStart },
    { 0x15a, ScriptBuiltin_RunUnitActionCommand },
    { 0x15b, ScriptBuiltin_SetPresentationContextActive },
    { 0x15c, ScriptBuiltin_ClearUnitBattleScriptExtraArgument },
    { 0x15d, ScriptBuiltin_RunUnitBattleScript },
    { 0x15e, ScriptBuiltin_FindAdjacentGeneratedReplacementTarget },
    { 0x15f, ScriptBuiltin_SetPrimaryTextArgumentOpcode15F },
    { 0x160, ScriptBuiltin_GetReplacementStockRecordId },
    { 0x162, ScriptBuiltin_SetPrimaryTextArgumentOpcode162 },
    { 0x163, ScriptBuiltin_SetTextPanelNormalBrightness },
    { 0x164, ScriptBuiltin_OpenPartyMenuForUnit },
    { 0x165, ScriptBuiltin_IsPartyMenuTaskAbsent },
    { 0x166, ScriptBuiltin_ApplyUnitAdjacencyTileFlags },
    { 0x167, ScriptBuiltin_ClearUnitAdjacencyTileFlags },
    { 0x168, ScriptBuiltin_SetCursorHeightWindowEnabled },
    { 0x169, ScriptBuiltin_GetUiActivityMask },
    { 0x16a, ScriptBuiltin_CallSpCalcEntry },
    { 0x16b, ScriptBuiltin_Op16BSetResultZero },
    { 0x16c, ScriptBuiltin_Op16CReturnTwo },
    { 0x16d, ScriptBuiltin_TryShowUnitMessageAndWait },
    { 0x16e, ScriptBuiltin_SetMapCursorModeReturningPrevious },
    { 0x16f, ScriptBuiltin_IsSceneModeTwelve },
    { 0x170, ScriptBuiltin_Op170ReturnTwo },
    { 0x171, ScriptBuiltin_SelectUnitAboveOrderLeaderWhenNonzero },
    { 0x172, ScriptBuiltin_RunSceneMenu },
    { 0x173, ScriptBuiltin_WaitForTextPanelInactive },
    { 0x174, ScriptBuiltin_PreparePartyMenuUnitAndYieldForever },
    { 0x175, ScriptBuiltin_CountUnitsForCurrentFilter },
    { 0x176, ScriptBuiltin_RefreshUnitStatusIconSelection },
    { 0x177, ScriptBuiltin_GetSceneResumeFlag },
    { 0x178, ScriptBuiltin_HasPendingCurrentUnitSet },
    { 0x179, ScriptBuiltin_ClearPendingCurrentUnitSet },
    { 0x17a, ScriptBuiltin_ApplySavedSelectorTileCodeTwelve },
    { 0x17b, ScriptBuiltin_ResetSceneModeToZero },
    { 0x17c, ScriptBuiltin_ApplyClanPubEntrySlotAssociations },
    { 0x17d, ScriptBuiltin_IsUnitSelectionIdle },
    { 0x17e, ScriptBuiltin_WaitForClanPubEntrySelectionAndCopySlots },
    { 0x17f, ScriptBuiltin_GetClanPubSelectedEntryIndicatorCount },
    { 0x180, ScriptBuiltin_InitializeEntrySlotWorkBuffer },
    { 0x181, ScriptBuiltin_FreeEntrySlotWorkBuffer },
    { 0x182, ScriptBuiltin_BeginUnitStripExitBlocking },
    { 0x183, ScriptBuiltin_GetWorkingEntrySlot },
    { 0x184, ScriptBuiltin_ReplaceWorkingEntrySlotUnits },
    { 0x185, ScriptBuiltin_IsSpriteResourceRequestListEmpty },
    { 0x186, ScriptBuiltin_ReplaceWorkingEntrySlot },
    { 0x187, ScriptBuiltin_ClearSavedSelectorAssociations },
    { 0x188, ScriptBuiltin_ApplyWorkingEntryAnimations },
    { 0x189, ScriptBuiltin_ApplyWorkingEntrySlots },
    { 0x18a, ScriptBuiltin_GetEntrySlotFromFormationPosition },
    { 0x18b, ScriptBuiltin_UsesAutomaticUnitCommandInput },
    { 0x18c, ScriptBuiltin_RunMessagePromptUntilClosed },
    { 0x18d, ScriptBuiltin_CountWorkingEntrySlots },
    { 0x18e, ScriptBuiltin_SyncWorkingEntrySlotsFromClanPub },
    { 0x18f, ScriptBuiltin_GetEntrySlotFormationPosition },
    { 0x190, ScriptBuiltin_ProcessUnitHideAndRemovalSequence },
    { 0x191, ScriptBuiltin_SetUnitStripEntryFlag },
    { 0x192, ScriptBuiltin_GetNextUnmarkedUnitStripUnit },
    { 0x193, ScriptBuiltin_TryProcessUnitTileInteractions },
    { 0x194, ScriptBuiltin_IsSceneModeSixteen },
    { 0x195, ScriptBuiltin_ResolveAndPresentUnitAction },
    { 0x196, ScriptBuiltin_ShowSegmentedTextPanelBlocking },
};
