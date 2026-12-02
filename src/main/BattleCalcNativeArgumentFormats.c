// Keep the original string addresses within the contiguous storage.
// linker-alias: gBattleCalcGetNativeStateArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0xc .data
// linker-alias: gBattleEffectEligibilityArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0x18 .data
// linker-alias: gBattleEffectRetryEligibilityArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0x24 .data
// linker-alias: gBattleEffectHitChanceArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0x30 .data
// linker-alias: gBattleEffectValueArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0x3c .data
// linker-alias: gBattleEffectPreviewOperationArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0x48 .data
// linker-alias: gBattleEffectUnsuccessfulOperationArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0x54 .data
// linker-alias: gBattleEffectPrimaryOperationArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0x60 .data
// linker-alias: gBattleEffectRemainderOperationArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0x6c .data
// linker-alias: gBattleEffectUnitPairHookArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0x78 .data
// linker-alias: gBattleEffectCompletionHookArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0x80 .data
// linker-alias: gBattleAbilityTargetSelectionCompletionArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0x88 .data
// linker-alias: gBattleResultFirstValueChannelOperationArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0x8c .data
// linker-alias: gBattleResultSecondValueChannelOperationArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0x98 .data
// linker-alias: gBattleTileInteractionValueQueryArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0xa4 .data
// linker-alias: gBattleTileInteractionApplyOperationArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0xac .data
// linker-alias: gBattleHeightChangeValueQueryArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0xb8 .data
// linker-alias: gBattleHeightChangeApplyValueArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0xc0 .data
// linker-alias: gBattleAbilityResourceCostArgumentFormat gBattleCalcSetNativeStateArgumentFormat 0xc8 .data
// linker-alias: gBattleQueuedStateChangeDropQueryArgumentFormatStorage gBattleCalcSetNativeStateArgumentFormat 0xd0 .data

char gBattleCalcSetNativeStateArgumentFormat[212] =
    "%d%d%d%d%d" "\0\0"
    "%d%d%d%d" "\0\0\0\0"
    "%d%d%d%d" "\0\0\0\0"
    "%d%d%d%d" "\0\0\0\0"
    "%d%d%d%d" "\0\0\0\0"
    "%d%d%d%d" "\0\0\0\0"
    "%d%d%d%d%d" "\0\0"
    "%d%d%d%d%d" "\0\0"
    "%d%d%d%d%d" "\0\0"
    "%d%d%d%d%d" "\0\0"
    "%d%d" "\0\0\0\0"
    "%d%d%d" "\0\0"
    "%d" "\0\0"
    "%d%d%d%d%d" "\0\0"
    "%d%d%d%d%d" "\0\0"
    "%d%d%d" "\0\0"
    "%d%d%d%d" "\0\0\0\0"
    "%d%d%d" "\0\0"
    "%d%d%d" "\0\0"
    "%d%d%d" "\0\0"
    "%d";
