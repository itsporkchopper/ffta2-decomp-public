#include "event_script_opcode.h"

extern EventScriptOpcodeFunction EventScript_OpRequestSceneTransition;
extern EventScriptOpcodeFunction EventScript_OpRequestMapUnloadAndWait;
extern EventScriptOpcodeFunction EventScript_OpForkThread;
extern EventScriptOpcodeFunction EventScript_OpForkAnonymousThread;
extern EventScriptOpcodeFunction EventScript_OpEndThread;
extern EventScriptOpcodeFunction EventScript_OpWaitThread;
extern EventScriptOpcodeFunction EventScript_OpKillThreads;
extern EventScriptOpcodeFunction EventScript_OpConfigureAndWaitScreenFade;
extern EventScriptOpcodeFunction EventScript_OpCreateUnitChoiceWindow;
extern EventScriptOpcodeFunction EventScript_OpWaitFramesU8;
extern EventScriptOpcodeFunction EventScript_OpWaitFramesU16;
extern EventScriptOpcodeFunction EventScript_OpWaitFramesU32;
extern EventScriptOpcodeFunction EventScript_OpSetOriginScene;
extern EventScriptOpcodeFunction EventScript_OpQueryBinaryValue;
extern EventScriptOpcodeFunction EventScript_OpDeferSelectedUnitRemovalUntilQueuesEmpty;
extern EventScriptOpcodeFunction EventScript_OpMoveMapView;
extern EventScriptOpcodeFunction EventScript_OpMoveMapViewToUnit;
extern EventScriptOpcodeFunction EventScript_OpStartSceneRuntime;
extern EventScriptOpcodeFunction EventScript_OpPlayStream;
extern EventScriptOpcodeFunction EventScript_OpDrainStream;
extern EventScriptOpcodeFunction EventScript_OpFadeStreamVolume;
extern EventScriptOpcodeFunction EventScript_OpLoadMidi;
extern EventScriptOpcodeFunction EventScript_OpUnloadMidi;
extern EventScriptOpcodeFunction EventScript_OpStartMidi;
extern EventScriptOpcodeFunction EventScript_OpFadeMidiVolume;
extern EventScriptOpcodeFunction EventScript_OpLoadSoundEffects;
extern EventScriptOpcodeFunction EventScript_OpUnloadSoundEffects;
extern EventScriptOpcodeFunction EventScript_OpPlaySoundEffect;
extern EventScriptOpcodeFunction EventScript_OpFadeSoundEffectVolume;
extern EventScriptOpcodeFunction EventScript_OpQueryTernaryValue;
extern EventScriptOpcodeFunction EventScript_OpEnd;
extern EventScriptOpcodeFunction EventScript_OpJumpRelative;
extern EventScriptOpcodeFunction EventScript_OpWriteSaveFlag;
extern EventScriptOpcodeFunction EventScript_OpWriteSavedByte;
extern EventScriptOpcodeFunction EventScript_OpEnqueueScript;
extern EventScriptOpcodeFunction EventScript_OpBeginSceneModeSequence;
extern EventScriptOpcodeFunction EventScript_OpCreateAndPlaceUnit;
extern EventScriptOpcodeFunction EventScript_OpQueueUnitStateAnimation;
extern EventScriptOpcodeFunction EventScript_OpTurnUnit;
extern EventScriptOpcodeFunction EventScript_OpBuildStraightPath;
extern EventScriptOpcodeFunction EventScript_OpQueueUnitMoveFromPathAndWait;
extern EventScriptOpcodeFunction EventScript_OpLoadPathDefinitions;
extern EventScriptOpcodeFunction EventScript_OpConcatenatePaths;
extern EventScriptOpcodeFunction EventScript_OpAppendEffectAttachmentTile;
extern EventScriptOpcodeFunction EventScript_OpLoadCommonSceneResources;
extern EventScriptOpcodeFunction EventScript_OpStopMidi;
extern EventScriptOpcodeFunction EventScript_OpBeginEntryDataPairLoads;
extern EventScriptOpcodeFunction EventScript_OpPlaceTemplateUnitsAndObjectsAndWait;
extern EventScriptOpcodeFunction EventScript_OpReleaseCommonSceneResources;
extern EventScriptOpcodeFunction EventScript_Op31NoOp;
extern EventScriptOpcodeFunction EventScript_Op32NoOp;
extern EventScriptOpcodeFunction EventScript_AdjustInventoryQuantity;
extern EventScriptOpcodeFunction EventScript_OpPlayUnitAnimation;
extern EventScriptOpcodeFunction EventScript_OpSetSavedEventState;
extern EventScriptOpcodeFunction EventScript_OpStopSoundEffects;
extern EventScriptOpcodeFunction EventScript_OpCreateUnitPositionTask;
extern EventScriptOpcodeFunction EventScript_OpLoadCurrentEffectResource;
extern EventScriptOpcodeFunction EventScript_OpAppendSelectionValues;
extern EventScriptOpcodeFunction EventScript_OpCreateSelectedEfxInstance;
extern EventScriptOpcodeFunction EventScript_OpWaitCurrentEffectPlayback;
extern EventScriptOpcodeFunction EventScript_OpReleaseCurrentEffectResource;
extern EventScriptOpcodeFunction EventScript_OpSetQuadVisibilityOrWaitSavedAnimations;
extern EventScriptOpcodeFunction EventScript_OpStartMapTextureAnimation;
extern EventScriptOpcodeFunction EventScript_OpStopMapTextureAnimation;
extern EventScriptOpcodeFunction EventScript_OpSetUnitTilePositionAndTurn;
extern EventScriptOpcodeFunction EventScript_OpQueueUnitPositionMove;
extern EventScriptOpcodeFunction EventScript_OpSyncUnitActorDirectionAndPlacement;
extern EventScriptOpcodeFunction EventScript_OpBeginOverlayLoadHandshakeAndWait;
extern EventScriptOpcodeFunction EventScript_OpSetUnitOpacityEnabled;
extern EventScriptOpcodeFunction EventScript_OpSetUnitAppearance;
extern EventScriptOpcodeFunction EventScript_OpSetPaletteTransform;
extern EventScriptOpcodeFunction EventScript_OpSetUnitDepthOffset;
extern EventScriptOpcodeFunction EventScript_OpStartCurrentEfxSequence;
extern EventScriptOpcodeFunction EventScript_OpPlayUnitAnimationWithLayerPalettes;
extern EventScriptOpcodeFunction EventScript_OpSetRemappedSceneActionMode;
extern EventScriptOpcodeFunction EventScript_OpCreateTemplateChoiceWindow;
extern EventScriptOpcodeFunction EventScript_OpApplyEntryGroupResult;
extern EventScriptOpcodeFunction EventScript_OpSetOrClearCurrentSceneEntryMapping;
extern EventScriptOpcodeFunction EventScript_OpSetTransitionEntryAndQueuedScript;
extern EventScriptOpcodeFunction EventScript_OpApplyAuxPlaybackPositions;
extern EventScriptOpcodeFunction EventScript_OpReleaseSavedAuxPlaybackNode;
extern EventScriptOpcodeFunction EventScript_OpQueryUnaryValue;
extern EventScriptOpcodeFunction EventScript_OpCallVmFunction;
extern EventScriptOpcodeFunction EventScript_OpSelectUnitFacing;
extern EventScriptOpcodeFunction EventScript_OpPlayMenuEffect;
extern EventScriptOpcodeFunction EventScript_OpConcatenatePathsAndQueueUnitMove;
extern EventScriptOpcodeFunction EventScript_OpUpdateSavedTileFlagRectangle;
extern EventScriptOpcodeFunction EventScript_OpAssignOrClearUnitSelector;
extern EventScriptOpcodeFunction EventScript_OpDeferFilteredBattleUnitRemovalUntilQueuesEmpty;
extern EventScriptOpcodeFunction EventScript_OpCreateMessageWindowTask;
extern EventScriptOpcodeFunction EventScript_OpWaitForEffectSignaledUnit;
extern EventScriptOpcodeFunction EventScript_OpSetActorPaletteEffectsAndWait;
extern EventScriptOpcodeFunction EventScript_OrUnitFlags;
extern EventScriptOpcodeFunction EventScript_OpSetTileFlagGridPrefixByte;
extern EventScriptOpcodeFunction EventScript_OpSetUnitVisualTaskAndWait;
extern EventScriptOpcodeFunction EventScript_OpInterruptOrRestoreMapEfxSequence;
extern EventScriptOpcodeFunction EventScript_OpCreateEfxOffsetMoveTask;
extern EventScriptOpcodeFunction EventScript_OpCreateUnitRemovalTask;
extern EventScriptOpcodeFunction EventScript_Op62NoOp;
extern EventScriptOpcodeFunction EventScript_OpCreateUnitEntranceTask;
extern EventScriptOpcodeFunction EventScript_OpBranchOnSaveFlag;
extern EventScriptOpcodeFunction EventScript_OpBranchOnValueComparison;
extern EventScriptOpcodeFunction EventScript_OpBranchOnUnitOrSceneCondition;
extern EventScriptOpcodeFunction EventScript_OpClearTrackedEfxSequences;
extern EventScriptOpcodeFunction EventScript_OpCreateTrackedEfxInstance;
extern EventScriptOpcodeFunction EventScript_OpWaitTrackedCommonEfxSequence;
extern EventScriptOpcodeFunction EventScript_OpTryReleaseTrackedEfxByKey;
extern EventScriptOpcodeFunction EventScript_OpStartTrackedCommonEfxSequence;
extern EventScriptOpcodeFunction EventScript_OpWriteSavedThreeBitValue;
extern EventScriptOpcodeFunction EventScript_OpLoadSubTilemaps;
extern EventScriptOpcodeFunction EventScript_OpLoadOrReleaseSignalTexture;
extern EventScriptOpcodeFunction EventScript_OpMarkEligibleUnitsForEntryPlacement;
extern EventScriptOpcodeFunction EventScript_OpPlaceMarkedRosterUnitsAndWait;
extern EventScriptOpcodeFunction EventScript_OpAddClampedSavedValue;
extern EventScriptOpcodeFunction EventScript_OpSetWorldMapShipLineTravelMode;
extern EventScriptOpcodeFunction EventScript_OpConfigureFullscreenOverlay;
extern EventScriptOpcodeFunction EventScript_OpSetMapObjectAuxPlaybackEnabled;
extern EventScriptOpcodeFunction EventScript_OpRemoveMapObjectByIndex;
extern EventScriptOpcodeFunction EventScript_OpSetUnitActorVisible;
extern EventScriptOpcodeFunction EventScript_OpStartUnitPresentationAndWait;
extern EventScriptOpcodeFunction EventScript_OpConfigureMainScreenFadeAndWait;
extern EventScriptOpcodeFunction EventScript_OpPlaceConfiguredUnitAndWait;
extern EventScriptOpcodeFunction EventScript_OpCreateArgumentMessageWindowTask;
extern EventScriptOpcodeFunction EventScript_OpAssociateEntrySlotUnit;
extern EventScriptOpcodeFunction EventScript_OpQueueWeaponAnimation;
extern EventScriptOpcodeFunction EventScript_OpUpdateAdjacentSavedTileFlags;
extern EventScriptOpcodeFunction EventScript_OpDisableMainScreenFadeOverlay;
extern EventScriptOpcodeFunction EventScript_OpSetUnitAiProgramIndex;
extern EventScriptOpcodeFunction EventScript_OpLoadUnitAnimationBindingsAndWait;
extern EventScriptOpcodeFunction EventScript_OpLoadCommonSoundBank;
extern EventScriptOpcodeFunction EventScript_OpOpenFiveChoiceWindowAndWait;
extern EventScriptOpcodeFunction EventScript_OpSetEfxSceneRuntimeState;
extern EventScriptOpcodeFunction EventScript_OpResetUnitTypeAndBaseProperties;
extern EventScriptOpcodeFunction EventScript_OpOpenSavedCounterAdjustmentWindowAndWait;
extern EventScriptOpcodeFunction EventScript_OpStartUnitEntranceAndWait;
extern EventScriptOpcodeFunction EventScript_OpApplySceneUnitCountAndFlagChecks;
extern EventScriptOpcodeFunction EventScript_OpRestoreSceneAndResumeScript;
extern EventScriptOpcodeFunction EventScript_OpPlaceUnitAndWaitForActorQueues;
extern EventScriptOpcodeFunction EventScript_OpSetOrClearEntryMapping;
extern EventScriptOpcodeFunction EventScript_OpStartSavedSubDisplaySetupAndWait;
extern EventScriptOpcodeFunction EventScript_OpRemoveUnitToBackup;
extern EventScriptOpcodeFunction EventScript_OpRestoreUnitFromBackup;
extern EventScriptOpcodeFunction EventScript_OpPrepareTemplateUnitMenu;
extern EventScriptOpcodeFunction EventScript_OpStartNameEntry;
extern EventScriptOpcodeFunction EventScript_Op90NoOp;
extern EventScriptOpcodeFunction EventScript_OpSetSelectedUnitReadinessAboveOrderLeader;
extern EventScriptOpcodeFunction EventScript_OpOpenDefaultNumericWindowAndWait;
extern EventScriptOpcodeFunction EventScript_OpCloseDefaultNumericWindowAndWait;
extern EventScriptOpcodeFunction EventScript_OpAdjustDefaultAnimatedNumberAndWait;
extern EventScriptOpcodeFunction EventScript_OpRequestWirelessOverlayCommand;
extern EventScriptOpcodeFunction EventScript_OpWaitForWirelessOverlayResult;
extern EventScriptOpcodeFunction EventScript_OpBranchOnWirelessOverlayResultEquals;
extern EventScriptOpcodeFunction EventScript_OpPlaySelectedSoundEffect;
extern EventScriptOpcodeFunction EventScript_OpStopSelectedSoundEffect;
extern EventScriptOpcodeFunction EventScript_OpFadeSelectedSoundEffectVolume;
extern EventScriptOpcodeFunction EventScript_OpSetPendingSceneResourceEntry;
extern EventScriptOpcodeFunction EventScript_OpStartCharaMakeAndWait;
extern EventScriptOpcodeFunction EventScript_OpAssignSelectorToUnitAtTile;
extern EventScriptOpcodeFunction EventScript_OpSetOrClearMessageImageOrderAndFlag;
extern EventScriptOpcodeFunction EventScript_OpClearFlaggedEntryDayCountdown;
extern EventScriptOpcodeFunction EventScript_OpLearnUnitAbility;
extern EventScriptOpcodeFunction EventScript_OpSelectMessageRecord;
extern EventScriptOpcodeFunction EventScript_OpWaitForResourceAndActorQueues;
extern EventScriptOpcodeFunction EventScript_OpAdvanceCalendarDays;
extern EventScriptOpcodeFunction EventScript_OpReleaseSceneResourcesAndWaitForShutdown;
extern EventScriptOpcodeFunction EventScript_OpSetSecondarySaveBitFourteen;
extern EventScriptOpcodeFunction EventScript_OpSetUnitDisplacementBlockFlag;
extern EventScriptOpcodeFunction EventScript_OpDuckStreamVolume;
extern EventScriptOpcodeFunction EventScript_OpWaitUnitActorQueue;
extern EventScriptOpcodeFunction EventScript_OpShowAllActorsOpaque;
extern EventScriptOpcodeFunction EventScript_OpSetUnitAiProgramOverride;
extern EventScriptOpcodeFunction EventScript_OpStartSaveWriteOverlayAndWait;
extern EventScriptOpcodeFunction EventScript_OpSetReadChunkSizeAfterPendingReads;
extern EventScriptOpcodeFunction EventScript_OpADNoOp;
extern EventScriptOpcodeFunction EventScript_OpStartOrRequestInputFadeOutTaskExit;
extern EventScriptOpcodeFunction EventScript_OpStartWorldMapMusicChange;
extern EventScriptOpcodeFunction EventScript_OpQueueUnitAnimation;
extern EventScriptOpcodeFunction EventScript_QueueUnitAnimationWait;
extern EventScriptOpcodeFunction EventScript_OpSetEntryResultRosterFallbackRequested;
extern EventScriptOpcodeFunction EventScript_OpCreateCustomArgumentMessageWindowTask;
extern EventScriptOpcodeFunction EventScript_OpReleaseCurrentActionList;
extern EventScriptOpcodeFunction EventScript_OpClearUnitEntryPlacementFlag;
extern EventScriptOpcodeFunction EventScript_OpSetStaffRollReturnToTitle;
extern EventScriptOpcodeFunction EventScript_OpSetUnitAlphaFactorLocked;
extern EventScriptOpcodeFunction EventScript_StoreMatchingUnitCount;

// linker-alias: gEventScriptOpcodeHandlers gEventScriptOpcodeTable 4 .rodata
const EventScriptOpcode gEventScriptOpcodeTable[] = {
    { 6, EventScript_OpRequestSceneTransition },
    { 2, EventScript_OpRequestMapUnloadAndWait },
    { 7, EventScript_OpForkThread },
    { 6, EventScript_OpForkAnonymousThread },
    { 2, EventScript_OpEndThread },
    { 3, EventScript_OpWaitThread },
    { 2, EventScript_OpKillThreads },
    { 5, EventScript_OpConfigureAndWaitScreenFade },
    { 6, EventScript_OpCreateUnitChoiceWindow },
    { 3, EventScript_OpWaitFramesU8 },
    { 4, EventScript_OpWaitFramesU16 },
    { 6, EventScript_OpWaitFramesU32 },
    { 3, EventScript_OpSetOriginScene },
    { 7, EventScript_OpQueryBinaryValue },
    { 3, EventScript_OpDeferSelectedUnitRemovalUntilQueuesEmpty },
    { 8, EventScript_OpMoveMapView },
    { 5, EventScript_OpMoveMapViewToUnit },
    { 3, EventScript_OpStartSceneRuntime },
    { 4, EventScript_OpPlayStream },
    { 2, EventScript_OpDrainStream },
    { 5, EventScript_OpFadeStreamVolume },
    { 3, EventScript_OpLoadMidi },
    { 2, EventScript_OpUnloadMidi },
    { 2, EventScript_OpStartMidi },
    { 5, EventScript_OpFadeMidiVolume },
    { 3, EventScript_OpLoadSoundEffects },
    { 2, EventScript_OpUnloadSoundEffects },
    { 3, EventScript_OpPlaySoundEffect },
    { 5, EventScript_OpFadeSoundEffectVolume },
    { 9, EventScript_OpQueryTernaryValue },
    { 2, EventScript_OpEnd },
    { 6, EventScript_OpJumpRelative },
    { 5, EventScript_OpWriteSaveFlag },
    { 5, EventScript_OpWriteSavedByte },
    { 4, EventScript_OpEnqueueScript },
    { 3, EventScript_OpBeginSceneModeSequence },
    { 7, EventScript_OpCreateAndPlaceUnit },
    { 4, EventScript_OpQueueUnitStateAnimation },
    { 4, EventScript_OpTurnUnit },
    { 5, EventScript_OpBuildStraightPath },
    { 5, EventScript_OpQueueUnitMoveFromPathAndWait },
    { 6, EventScript_OpLoadPathDefinitions },
    { 4, EventScript_OpConcatenatePaths },
    { 4, EventScript_OpAppendEffectAttachmentTile },
    { 2, EventScript_OpLoadCommonSceneResources },
    { 2, EventScript_OpStopMidi },
    { 4, EventScript_OpBeginEntryDataPairLoads },
    { 3, EventScript_OpPlaceTemplateUnitsAndObjectsAndWait },
    { 2, EventScript_OpReleaseCommonSceneResources },
    { 4, EventScript_Op31NoOp },
    { 4, EventScript_Op32NoOp },
    { 5, EventScript_AdjustInventoryQuantity },
    { 6, EventScript_OpPlayUnitAnimation },
    { 4, EventScript_OpSetSavedEventState },
    { 2, EventScript_OpStopSoundEffects },
    { 12, EventScript_OpCreateUnitPositionTask },
    { 6, EventScript_OpLoadCurrentEffectResource },
    { 4, EventScript_OpAppendSelectionValues },
    { 3, EventScript_OpCreateSelectedEfxInstance },
    { 2, EventScript_OpWaitCurrentEffectPlayback },
    { 2, EventScript_OpReleaseCurrentEffectResource },
    { 4, EventScript_OpSetQuadVisibilityOrWaitSavedAnimations },
    { 6, EventScript_OpStartMapTextureAnimation },
    { 3, EventScript_OpStopMapTextureAnimation },
    { 5, EventScript_OpSetUnitTilePositionAndTurn },
    { 10, EventScript_OpQueueUnitPositionMove },
    { 3, EventScript_OpSyncUnitActorDirectionAndPlacement },
    { 2, EventScript_OpBeginOverlayLoadHandshakeAndWait },
    { 4, EventScript_OpSetUnitOpacityEnabled },
    { 7, EventScript_OpSetUnitAppearance },
    { 4, EventScript_OpSetPaletteTransform },
    { 4, EventScript_OpSetUnitDepthOffset },
    { 3, EventScript_OpStartCurrentEfxSequence },
    { 6, EventScript_OpPlayUnitAnimationWithLayerPalettes },
    { 3, EventScript_OpSetRemappedSceneActionMode },
    { 7, EventScript_OpCreateTemplateChoiceWindow },
    { 2, EventScript_OpApplyEntryGroupResult },
    { 3, EventScript_OpSetOrClearCurrentSceneEntryMapping },
    { 5, EventScript_OpSetTransitionEntryAndQueuedScript },
    { 8, EventScript_OpApplyAuxPlaybackPositions },
    { 3, EventScript_OpReleaseSavedAuxPlaybackNode },
    { 5, EventScript_OpQueryUnaryValue },
    { 11, EventScript_OpCallVmFunction },
    { 5, EventScript_OpSelectUnitFacing },
    { 3, EventScript_OpPlayMenuEffect },
    { 5, EventScript_OpConcatenatePathsAndQueueUnitMove },
    { 5, EventScript_OpUpdateSavedTileFlagRectangle },
    { 4, EventScript_OpAssignOrClearUnitSelector },
    { 3, EventScript_OpDeferFilteredBattleUnitRemovalUntilQueuesEmpty },
    { 7, EventScript_OpCreateMessageWindowTask },
    { 3, EventScript_OpWaitForEffectSignaledUnit },
    { 3, EventScript_OpSetActorPaletteEffectsAndWait },
    { 5, EventScript_OrUnitFlags },
    { 4, EventScript_OpSetTileFlagGridPrefixByte },
    { 5, EventScript_OpSetUnitVisualTaskAndWait },
    { 3, EventScript_OpInterruptOrRestoreMapEfxSequence },
    { 10, EventScript_OpCreateEfxOffsetMoveTask },
    { 5, EventScript_OpCreateUnitRemovalTask },
    { 8, EventScript_Op62NoOp },
    { 9, EventScript_OpCreateUnitEntranceTask },
    { 6, EventScript_OpBranchOnSaveFlag },
    { 9, EventScript_OpBranchOnValueComparison },
    { 9, EventScript_OpBranchOnUnitOrSceneCondition },
    { 2, EventScript_OpClearTrackedEfxSequences },
    { 4, EventScript_OpCreateTrackedEfxInstance },
    { 3, EventScript_OpWaitTrackedCommonEfxSequence },
    { 3, EventScript_OpTryReleaseTrackedEfxByKey },
    { 4, EventScript_OpStartTrackedCommonEfxSequence },
    { 5, EventScript_OpWriteSavedThreeBitValue },
    { 2, EventScript_OpLoadSubTilemaps },
    { 3, EventScript_OpLoadOrReleaseSignalTexture },
    { 2, EventScript_OpMarkEligibleUnitsForEntryPlacement },
    { 2, EventScript_OpPlaceMarkedRosterUnitsAndWait },
    { 4, EventScript_OpAddClampedSavedValue },
    { 3, EventScript_OpSetWorldMapShipLineTravelMode },
    { 3, EventScript_OpConfigureFullscreenOverlay },
    { 3, EventScript_OpSetMapObjectAuxPlaybackEnabled },
    { 3, EventScript_OpRemoveMapObjectByIndex },
    { 4, EventScript_OpSetUnitActorVisible },
    { 3, EventScript_OpStartUnitPresentationAndWait },
    { 5, EventScript_OpConfigureMainScreenFadeAndWait },
    { 8, EventScript_OpPlaceConfiguredUnitAndWait },
    { 6, EventScript_OpCreateArgumentMessageWindowTask },
    { 5, EventScript_OpAssociateEntrySlotUnit },
    { 6, EventScript_OpQueueWeaponAnimation },
    { 5, EventScript_OpUpdateAdjacentSavedTileFlags },
    { 2, EventScript_OpDisableMainScreenFadeOverlay },
    { 5, EventScript_OpSetUnitAiProgramIndex },
    { 5, EventScript_OpLoadUnitAnimationBindingsAndWait },
    { 3, EventScript_OpLoadCommonSoundBank },
    { 3, EventScript_OpOpenFiveChoiceWindowAndWait },
    { 3, EventScript_OpSetEfxSceneRuntimeState },
    { 3, EventScript_OpResetUnitTypeAndBaseProperties },
    { 3, EventScript_OpOpenSavedCounterAdjustmentWindowAndWait },
    { 10, EventScript_OpStartUnitEntranceAndWait },
    { 2, EventScript_OpApplySceneUnitCountAndFlagChecks },
    { 3, EventScript_OpRestoreSceneAndResumeScript },
    { 9, EventScript_OpPlaceUnitAndWaitForActorQueues },
    { 5, EventScript_OpSetOrClearEntryMapping },
    { 2, EventScript_OpStartSavedSubDisplaySetupAndWait },
    { 3, EventScript_OpRemoveUnitToBackup },
    { 2, EventScript_OpRestoreUnitFromBackup },
    { 4, EventScript_OpPrepareTemplateUnitMenu },
    { 3, EventScript_OpStartNameEntry },
    { 3, EventScript_Op90NoOp },
    { 3, EventScript_OpSetSelectedUnitReadinessAboveOrderLeader },
    { 3, EventScript_OpOpenDefaultNumericWindowAndWait },
    { 2, EventScript_OpCloseDefaultNumericWindowAndWait },
    { 4, EventScript_OpAdjustDefaultAnimatedNumberAndWait },
    { 6, EventScript_OpRequestWirelessOverlayCommand },
    { 2, EventScript_OpWaitForWirelessOverlayResult },
    { 8, EventScript_OpBranchOnWirelessOverlayResultEquals },
    { 4, EventScript_OpPlaySelectedSoundEffect },
    { 3, EventScript_OpStopSelectedSoundEffect },
    { 6, EventScript_OpFadeSelectedSoundEffectVolume },
    { 4, EventScript_OpSetPendingSceneResourceEntry },
    { 2, EventScript_OpStartCharaMakeAndWait },
    { 5, EventScript_OpAssignSelectorToUnitAtTile },
    { 4, EventScript_OpSetOrClearMessageImageOrderAndFlag },
    { 4, EventScript_OpClearFlaggedEntryDayCountdown },
    { 5, EventScript_OpLearnUnitAbility },
    { 3, EventScript_OpSelectMessageRecord },
    { 2, EventScript_OpWaitForResourceAndActorQueues },
    { 3, EventScript_OpAdvanceCalendarDays },
    { 2, EventScript_OpReleaseSceneResourcesAndWaitForShutdown },
    { 2, EventScript_OpSetSecondarySaveBitFourteen },
    { 4, EventScript_OpSetUnitDisplacementBlockFlag },
    { 3, EventScript_OpDuckStreamVolume },
    { 3, EventScript_OpWaitUnitActorQueue },
    { 2, EventScript_OpShowAllActorsOpaque },
    { 5, EventScript_OpSetUnitAiProgramOverride },
    { 2, EventScript_OpStartSaveWriteOverlayAndWait },
    { 3, EventScript_OpSetReadChunkSizeAfterPendingReads },
    { 3, EventScript_OpADNoOp },
    { 3, EventScript_OpStartOrRequestInputFadeOutTaskExit },
    { 3, EventScript_OpStartWorldMapMusicChange },
    { 6, EventScript_OpQueueUnitAnimation },
    { 3, EventScript_QueueUnitAnimationWait },
    { 3, EventScript_OpSetEntryResultRosterFallbackRequested },
    { 7, EventScript_OpCreateCustomArgumentMessageWindowTask },
    { 2, EventScript_OpReleaseCurrentActionList },
    { 3, EventScript_OpClearUnitEntryPlacementFlag },
    { 2, EventScript_OpSetStaffRollReturnToTitle },
    { 4, EventScript_OpSetUnitAlphaFactorLocked },
    { 4, EventScript_StoreMatchingUnitCount },
};
