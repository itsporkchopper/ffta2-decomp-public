// Keep the original string addresses within the contiguous storage.
// linker-alias: gBattleVisualFindActionUnitAtTileArgumentFormat gBattleVisualActionAnimationScriptArgumentFormat 0x8 .data
// linker-alias: gBattleScriptPresentUnitActionStepArgumentFormat gBattleVisualActionAnimationScriptArgumentFormat 0x10 .data
// linker-alias: gBattleScriptSetActionStepIndexArgumentFormat gBattleVisualActionAnimationScriptArgumentFormat 0x18 .data
// linker-alias: gBattleScriptStartItemEffectSequenceArgumentFormat gBattleVisualActionAnimationScriptArgumentFormat 0x1c .data
// linker-alias: gBattleScriptRequestAnimationCompletionReportArgumentFormat gBattleVisualActionAnimationScriptArgumentFormat 0x24 .data
// linker-alias: gBattleScriptTestActionUnitStepFlagsArgumentFormat gBattleVisualActionAnimationScriptArgumentFormat 0x28 .data
// linker-alias: gBattleScriptSetUnitValueIndicatorsEnabledArgumentFormat gBattleVisualActionAnimationScriptArgumentFormat 0x30 .data
// linker-alias: gBattleScriptSetUnitFadeEnabledArgumentFormat gBattleVisualActionAnimationScriptArgumentFormat 0x34 .data

char gBattleVisualActionAnimationScriptArgumentFormat[56] =
    "%d%d" "\0\0\0\0"
    "%d%d" "\0\0\0\0"
    "%d%d%d" "\0\0"
    "%d" "\0\0"
    "%d%d%d" "\0\0"
    "%d" "\0\0"
    "%d%d" "\0\0\0\0"
    "%d" "\0\0"
    "%d";
