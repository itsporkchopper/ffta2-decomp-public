// Keep the original string addresses within the contiguous storage.
// linker-alias: gBattleRuntimeFallbackUnitQueryArgumentFormat gBattleRuntimeCurrentUnitQueryArgumentFormat 0x4 .data
// linker-alias: gBattleRuntimeUnitSelectionChangeArgumentFormat gBattleRuntimeCurrentUnitQueryArgumentFormat 0x8 .data

char gBattleRuntimeCurrentUnitQueryArgumentFormat[12] =
    "" "\0\0\0\0"
    "" "\0\0\0\0"
    "%d";
