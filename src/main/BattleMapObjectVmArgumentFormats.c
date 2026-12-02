// Keep the original string addresses within the contiguous storage.
// linker-alias: gBattleMapObjectTileInteractionQueryArgumentFormat gBattleMapObjectUnitDropQueryArgumentFormat 0x4 .data
// linker-alias: gBattleMapObjectTileInteractionEffectCalcArgumentFormat gBattleMapObjectUnitDropQueryArgumentFormat 0xc .data
// linker-alias: gBattleMapObjectPostInteractionEmptyArgumentFormat gBattleMapObjectUnitDropQueryArgumentFormat 0x18 .data
// linker-alias: gBattleMapObjectSelectItemByCalculationArgumentFormat gBattleMapObjectUnitDropQueryArgumentFormat 0x1c .data

char gBattleMapObjectUnitDropQueryArgumentFormat[36] =
    "%d" "\0\0"
    "%d%d%d" "\0\0"
    "%d%d%d%d" "\0\0\0\0"
    "" "\0\0\0\0"
    "%d%d%d";
