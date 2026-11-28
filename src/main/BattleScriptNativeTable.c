#include "script_vm_native.h"

extern ScriptVmNativeFunction BattleScriptNative_GetUnitActorEffectiveWorldPosition;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorWorldPosition;
extern ScriptVmNativeFunction BattleScriptNative_LoadUnitActorAnimationBindings;
extern ScriptVmNativeFunction BattleScriptNative_WaitSpriteResourceRequests;
extern ScriptVmNativeFunction BattleScriptNative_GetActionUnitByIndex;
extern ScriptVmNativeFunction BattleScriptNative_GetActionTile;
extern ScriptVmNativeFunction BattleScriptNative_GetUnitActorAlpha;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorAlpha;
extern ScriptVmNativeFunction BattleScriptNative_GetUnitActorColor;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorColor;
extern ScriptVmNativeFunction BattleScriptNative_IsUnitActorVisible;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorVisible;
extern ScriptVmNativeFunction BattleScriptNative_PlayUnitActorAnimation;
extern ScriptVmNativeFunction BattleScriptNative_GetUnitActorAnimationAndDirection;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorAnimationLooping;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorAnimationPaused;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorRotation;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorScale;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorPivot;
extern ScriptVmNativeFunction BattleScriptNative_GetUnitActorDirection;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorDirection;
extern ScriptVmNativeFunction BattleScriptNative_ClearCurvePoints;
extern ScriptVmNativeFunction BattleScriptNative_AddCurvePoint;
extern ScriptVmNativeFunction BattleScriptNative_EvaluateCurvePoint;
extern ScriptVmNativeFunction BattleScriptNative_SetCurveRange;
extern ScriptVmNativeFunction BattleScriptNative_GetDirectionDelta;
extern ScriptVmNativeFunction BattleScriptNative_GetSurfaceHeightAtWorldPosition;
extern ScriptVmNativeFunction BattleScriptNative_QueueUnitActorStateAnimation;
extern ScriptVmNativeFunction BattleScriptNative_StartCounterTask;
extern ScriptVmNativeFunction BattleScriptNative_GetTileSurfaceWorldPosition;
extern ScriptVmNativeFunction BattleScriptNative_CreateUnitActorAfterimages;
extern ScriptVmNativeFunction BattleScriptNative_DestroyUnitActorAfterimages;
extern ScriptVmNativeFunction BattleScriptNative_UpdateUnitActorAfterimages;
extern ScriptVmNativeFunction BattleScriptNative_MoveCameraToWorldPosition;
extern ScriptVmNativeFunction BattleScriptNative_WaitCameraMove;
extern ScriptVmNativeFunction BattleScriptNative_StartCurrentEffectSequence;
extern ScriptVmNativeFunction BattleScriptNative_GetActionAbilityId;
extern ScriptVmNativeFunction BattleScriptNative_StartEffectSequenceWithParameters;
extern ScriptVmNativeFunction BattleScriptNative_WasActionEffectRequested;
extern ScriptVmNativeFunction BattleScriptNative_IsActionEffectAndActorPhaseComplete;
extern ScriptVmNativeFunction BattleScriptNative_RequestCachedWeaponAnimationLayerChange;
extern ScriptVmNativeFunction BattleScriptNative_PauseUnitAnimationAtLayerEvents;
extern ScriptVmNativeFunction BattleScriptNative_SetUnsortedSpritePositionCallbackFlag;
extern ScriptVmNativeFunction BattleScriptNative_QueueUnitActorAnimation;
extern ScriptVmNativeFunction BattleScriptNative_InitDropItemRenderer;
extern ScriptVmNativeFunction BattleScriptNative_DestroyDropItemRenderer;
extern ScriptVmNativeFunction BattleScriptNative_CreateDropItemInstance;
extern ScriptVmNativeFunction BattleScriptNative_ReleaseDropItemInstance;
extern ScriptVmNativeFunction BattleScriptNative_SetDropItemWorldPosition;
extern ScriptVmNativeFunction BattleScriptNative_SetDropItemAlpha;
extern ScriptVmNativeFunction BattleScriptNative_SetDropItemScale;
extern ScriptVmNativeFunction BattleScriptNative_HasMatchingActionUnitOrMissingEntry;
extern ScriptVmNativeFunction BattleScriptNative_PassesActionUnitAbilityLearningStepGate;
extern ScriptVmNativeFunction BattleScriptNative_DiscardArgument;
extern ScriptVmNativeFunction BattleScriptNative_QueueUnitActorCommand0B;
extern ScriptVmNativeFunction BattleScriptNative_ProjectWorldPositionAndDiscard;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorAnimationLayerVisible;
extern ScriptVmNativeFunction BattleScriptNative_QueueUnitActorStateAnimationWithMode;
extern ScriptVmNativeFunction BattleScriptNative_QueueActorStateAnimationTransitions;
extern ScriptVmNativeFunction BattleScriptNative_TurnUnitActor;
extern ScriptVmNativeFunction BattleScriptNative_GetDirectionFromDelta;
extern ScriptVmNativeFunction BattleScriptNative_StartCommonEffect;
extern ScriptVmNativeFunction BattleScriptNative_RequestEffectRelease;
extern ScriptVmNativeFunction BattleScriptNative_SetItemIconRendererEnabled;
extern ScriptVmNativeFunction BattleScriptNative_CreateItemIconInstance;
extern ScriptVmNativeFunction BattleScriptNative_SetItemIconScale;
extern ScriptVmNativeFunction BattleScriptNative_SetItemIconWorldPosition;
extern ScriptVmNativeFunction BattleScriptNative_SetItemIconAlpha;
extern ScriptVmNativeFunction BattleScriptNative_SetItemIconRotation;
extern ScriptVmNativeFunction BattleScriptNative_DestroyItemIconInstance;
extern ScriptVmNativeFunction BattleScriptNative_SetItemIconDepthOffset;
extern ScriptVmNativeFunction BattleScriptNative_SetItemIconScreenOffset;
extern ScriptVmNativeFunction BattleScriptNative_WaitUnitActorAnimation;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorSceneCaptureExcluded;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorHideMark;
extern ScriptVmNativeFunction BattleScriptNative_RequestCurrentEffectRelease;
extern ScriptVmNativeFunction BattleScriptNative_SetOrResetUnitTypeFromSource;
extern ScriptVmNativeFunction BattleScriptNative_SetMapCursorModeFromBoolean;
extern ScriptVmNativeFunction BattleScriptNative_SetMapCursorTilePosition;
extern ScriptVmNativeFunction BattleScriptNative_CreateFilteredUnitList;
extern ScriptVmNativeFunction BattleScriptNative_DestroyUnitList;
extern ScriptVmNativeFunction BattleScriptNative_SortOrReplaceUnitList;
extern ScriptVmNativeFunction BattleScriptNative_GetUnitFromList;
extern ScriptVmNativeFunction BattleScriptNative_MoveCameraToUnitList;
extern ScriptVmNativeFunction BattleScriptNative_QueueUnitActorPaletteTint;
extern ScriptVmNativeFunction BattleScriptNative_GetActionSelectionArgument;
extern ScriptVmNativeFunction BattleScriptNative_SetPendingActionAnimationCueFlags;
extern ScriptVmNativeFunction BattleScriptNative_WaitActionAnimationHandled;
extern ScriptVmNativeFunction BattleScriptNative_AreEffectSequencesInactive;
extern ScriptVmNativeFunction BattleScriptNative_StartMappedEfxWithUnitInitialData;
extern ScriptVmNativeFunction BattleScriptNative_SetActorPaletteTransfersSuppressed;
extern ScriptVmNativeFunction BattleScriptNative_LoadSoundArchive;
extern ScriptVmNativeFunction BattleScriptNative_StartSoundSequence;
extern ScriptVmNativeFunction BattleScriptNative_FadeSoundPlayerVolume;
extern ScriptVmNativeFunction BattleScriptNative_UnloadSoundArchive;
extern ScriptVmNativeFunction BattleScriptNative_SetEfxOamSpriteDrawingSuppressed;
extern ScriptVmNativeFunction BattleScriptNative_GetActionUnitResultTileCoordinates;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActionOrTransitionFlag;
extern ScriptVmNativeFunction BattleScriptNative_GetUnitMovementSurfaceHeight;
extern ScriptVmNativeFunction BattleScriptNative_IsCurrentEffectSequenceActive;
extern ScriptVmNativeFunction BattleScriptNative_RefreshUnitResourceAndStatusIcons;
extern ScriptVmNativeFunction BattleScriptNative_StartSingleUnitStripTransition;
extern ScriptVmNativeFunction BattleScriptNative_IsUnitSelectionIdle;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorAnimationStepMode;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorAlphaFactor;
extern ScriptVmNativeFunction BattleScriptNative_SetSharedAttachmentOffset;
extern ScriptVmNativeFunction BattleScriptNative_CreatePooledEfxForUnit;
extern ScriptVmNativeFunction BattleScriptNative_StartPooledEffectSequence;
extern ScriptVmNativeFunction BattleScriptNative_WaitEffectSequence;
extern ScriptVmNativeFunction BattleScriptNative_ReadConfiguredPositionAndFlag;
extern ScriptVmNativeFunction BattleScriptNative_FindConfiguredPositionGroup;
extern ScriptVmNativeFunction BattleScriptNative_SetMapQuadGroupVisibleAndSaveState;
extern ScriptVmNativeFunction BattleScriptNative_FindUnitActorAtTile;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorFixedProjectionDepthEnabled;
extern ScriptVmNativeFunction BattleScriptNative_SetUnitActorDepthOffset;

const ScriptVmNativeEntry gBattleScriptNativeTable[] = {
    { 0x700, BattleScriptNative_GetUnitActorEffectiveWorldPosition },
    { 0x701, BattleScriptNative_SetUnitActorWorldPosition },
    { 0x708, BattleScriptNative_LoadUnitActorAnimationBindings },
    { 0x709, BattleScriptNative_WaitSpriteResourceRequests },
    { 0x70a, BattleScriptNative_GetActionUnitByIndex },
    { 0x70c, BattleScriptNative_GetActionTile },
    { 0x710, BattleScriptNative_GetUnitActorAlpha },
    { 0x711, BattleScriptNative_SetUnitActorAlpha },
    { 0x712, BattleScriptNative_GetUnitActorColor },
    { 0x713, BattleScriptNative_SetUnitActorColor },
    { 0x714, BattleScriptNative_IsUnitActorVisible },
    { 0x715, BattleScriptNative_SetUnitActorVisible },
    { 0x716, BattleScriptNative_PlayUnitActorAnimation },
    { 0x717, BattleScriptNative_GetUnitActorAnimationAndDirection },
    { 0x718, BattleScriptNative_SetUnitActorAnimationLooping },
    { 0x719, BattleScriptNative_SetUnitActorAnimationPaused },
    { 0x71a, BattleScriptNative_SetUnitActorRotation },
    { 0x71b, BattleScriptNative_SetUnitActorScale },
    { 0x71c, BattleScriptNative_SetUnitActorPivot },
    { 0x71d, BattleScriptNative_GetUnitActorDirection },
    { 0x71e, BattleScriptNative_SetUnitActorDirection },
    { 0x702, BattleScriptNative_ClearCurvePoints },
    { 0x703, BattleScriptNative_AddCurvePoint },
    { 0x704, BattleScriptNative_EvaluateCurvePoint },
    { 0x707, BattleScriptNative_SetCurveRange },
    { 0x705, BattleScriptNative_GetDirectionDelta },
    { 0x706, BattleScriptNative_GetSurfaceHeightAtWorldPosition },
    { 0x70b, BattleScriptNative_QueueUnitActorStateAnimation },
    { 0x740, BattleScriptNative_StartCounterTask },
    { 0x741, BattleScriptNative_GetTileSurfaceWorldPosition },
    { 0x742, BattleScriptNative_CreateUnitActorAfterimages },
    { 0x743, BattleScriptNative_DestroyUnitActorAfterimages },
    { 0x744, BattleScriptNative_UpdateUnitActorAfterimages },
    { 0x745, BattleScriptNative_MoveCameraToWorldPosition },
    { 0x746, BattleScriptNative_WaitCameraMove },
    { 0x747, BattleScriptNative_StartCurrentEffectSequence },
    { 0x70d, BattleScriptNative_GetActionAbilityId },
    { 0x748, BattleScriptNative_StartEffectSequenceWithParameters },
    { 0x749, BattleScriptNative_WasActionEffectRequested },
    { 0x74a, BattleScriptNative_IsActionEffectAndActorPhaseComplete },
    { 0x70f, BattleScriptNative_RequestCachedWeaponAnimationLayerChange },
    { 0x71f, BattleScriptNative_PauseUnitAnimationAtLayerEvents },
    { 0x74b, BattleScriptNative_SetUnsortedSpritePositionCallbackFlag },
    { 0x720, BattleScriptNative_QueueUnitActorAnimation },
    { 0x74c, BattleScriptNative_InitDropItemRenderer },
    { 0x74d, BattleScriptNative_DestroyDropItemRenderer },
    { 0x74e, BattleScriptNative_CreateDropItemInstance },
    { 0x74f, BattleScriptNative_ReleaseDropItemInstance },
    { 0x750, BattleScriptNative_SetDropItemWorldPosition },
    { 0x751, BattleScriptNative_SetDropItemAlpha },
    { 0x752, BattleScriptNative_SetDropItemScale },
    { 0x753, BattleScriptNative_HasMatchingActionUnitOrMissingEntry },
    { 0x721, BattleScriptNative_PassesActionUnitAbilityLearningStepGate },
    { 0x754, BattleScriptNative_DiscardArgument },
    { 0x755, BattleScriptNative_QueueUnitActorCommand0B },
    { 0x756, BattleScriptNative_ProjectWorldPositionAndDiscard },
    { 0x722, BattleScriptNative_SetUnitActorAnimationLayerVisible },
    { 0x723, BattleScriptNative_QueueUnitActorStateAnimationWithMode },
    { 0x724, BattleScriptNative_QueueActorStateAnimationTransitions },
    { 0x725, BattleScriptNative_TurnUnitActor },
    { 0x726, BattleScriptNative_GetDirectionFromDelta },
    { 0x757, BattleScriptNative_StartCommonEffect },
    { 0x758, BattleScriptNative_RequestEffectRelease },
    { 0x75a, BattleScriptNative_SetItemIconRendererEnabled },
    { 0x75b, BattleScriptNative_CreateItemIconInstance },
    { 0x75c, BattleScriptNative_SetItemIconScale },
    { 0x75d, BattleScriptNative_SetItemIconWorldPosition },
    { 0x75e, BattleScriptNative_SetItemIconAlpha },
    { 0x75f, BattleScriptNative_SetItemIconRotation },
    { 0x760, BattleScriptNative_DestroyItemIconInstance },
    { 0x761, BattleScriptNative_SetItemIconDepthOffset },
    { 0x762, BattleScriptNative_SetItemIconScreenOffset },
    { 0x727, BattleScriptNative_WaitUnitActorAnimation },
    { 0x728, BattleScriptNative_SetUnitActorSceneCaptureExcluded },
    { 0x729, BattleScriptNative_SetUnitActorHideMark },
    { 0x763, BattleScriptNative_RequestCurrentEffectRelease },
    { 0x764, BattleScriptNative_SetOrResetUnitTypeFromSource },
    { 0x765, BattleScriptNative_SetMapCursorModeFromBoolean },
    { 0x766, BattleScriptNative_SetMapCursorTilePosition },
    { 0x767, BattleScriptNative_CreateFilteredUnitList },
    { 0x768, BattleScriptNative_DestroyUnitList },
    { 0x769, BattleScriptNative_SortOrReplaceUnitList },
    { 0x76a, BattleScriptNative_GetUnitFromList },
    { 0x76b, BattleScriptNative_MoveCameraToUnitList },
    { 0x76c, BattleScriptNative_QueueUnitActorPaletteTint },
    { 0x72a, BattleScriptNative_GetActionSelectionArgument },
    { 0x76d, BattleScriptNative_SetPendingActionAnimationCueFlags },
    { 0x76e, BattleScriptNative_WaitActionAnimationHandled },
    { 0x76f, BattleScriptNative_AreEffectSequencesInactive },
    { 0x770, BattleScriptNative_StartMappedEfxWithUnitInitialData },
    { 0x778, BattleScriptNative_SetActorPaletteTransfersSuppressed },
    { 0x779, BattleScriptNative_LoadSoundArchive },
    { 0x77a, BattleScriptNative_StartSoundSequence },
    { 0x77b, BattleScriptNative_FadeSoundPlayerVolume },
    { 0x77c, BattleScriptNative_UnloadSoundArchive },
    { 0x77d, BattleScriptNative_SetEfxOamSpriteDrawingSuppressed },
    { 0x77f, BattleScriptNative_GetActionUnitResultTileCoordinates },
    { 0x780, BattleScriptNative_SetUnitActionOrTransitionFlag },
    { 0x781, BattleScriptNative_GetUnitMovementSurfaceHeight },
    { 0x782, BattleScriptNative_IsCurrentEffectSequenceActive },
    { 0x783, BattleScriptNative_RefreshUnitResourceAndStatusIcons },
    { 0x784, BattleScriptNative_StartSingleUnitStripTransition },
    { 0x785, BattleScriptNative_IsUnitSelectionIdle },
    { 0x72b, BattleScriptNative_SetUnitActorAnimationStepMode },
    { 0x72c, BattleScriptNative_SetUnitActorAlphaFactor },
    { 0x786, BattleScriptNative_SetSharedAttachmentOffset },
    { 0x788, BattleScriptNative_CreatePooledEfxForUnit },
    { 0x789, BattleScriptNative_StartPooledEffectSequence },
    { 0x78a, BattleScriptNative_WaitEffectSequence },
    { 0x78b, BattleScriptNative_ReadConfiguredPositionAndFlag },
    { 0x78c, BattleScriptNative_FindConfiguredPositionGroup },
    { 0x78d, BattleScriptNative_SetMapQuadGroupVisibleAndSaveState },
    { 0x72d, BattleScriptNative_FindUnitActorAtTile },
    { 0x72e, BattleScriptNative_SetUnitActorFixedProjectionDepthEnabled },
    { 0x72f, BattleScriptNative_SetUnitActorDepthOffset },
};
