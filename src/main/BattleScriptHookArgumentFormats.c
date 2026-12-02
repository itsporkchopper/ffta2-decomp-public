// Keep the original string addresses within the contiguous storage.
// linker-alias: gBattleScriptUnitFunctionArgumentsFormat gBattleScriptEntryFunctionArgumentsFormat 0x10 .data
// linker-alias: gBattleScriptUnitDisplacementHookArgumentFormatStorage gBattleScriptEntryFunctionArgumentsFormat 0x18 .data
// linker-alias: gBattleScriptUnitPresentationFallbackHookArgumentFormatStorage gBattleScriptEntryFunctionArgumentsFormat 0x20 .data
// linker-alias: gBattleScriptUnitOutcomeHookArgumentFormatStorage gBattleScriptEntryFunctionArgumentsFormat 0x28 .data
// linker-alias: gBattleScriptCommandLoopHookNoArgumentFormatStorage gBattleScriptEntryFunctionArgumentsFormat 0x2c .data

char gBattleScriptEntryFunctionArgumentsFormat[48] =
    "%d%d%d%d%d%d%d" "\0\0"
    "%d%d" "\0\0\0\0"
    "%d%d" "\0\0\0\0"
    "%d%d%d" "\0\0"
    "%d" "\0\0"
    "";
