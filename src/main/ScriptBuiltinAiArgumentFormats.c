// Keep the original string addresses within the contiguous storage.
// linker-alias: gScriptBuiltinQueueAiUnitTurnArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x8 .data
// linker-alias: gScriptBuiltinQueueAiAbilityActionArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0xc .data
// linker-alias: gScriptBuiltinGetListedAiUnitArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x14 .data
// linker-alias: gScriptBuiltinBuildFilteredSortedBattleUnitsArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x18 .data
// linker-alias: gScriptBuiltinGetListedAiAbilityArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x20 .data
// linker-alias: gScriptBuiltinBuildFilteredAiAbilityListArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x24 .data
// linker-alias: gScriptBuiltinSortAiAbilityListArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x28 .data
// linker-alias: gScriptBuiltinIsTileInAiAbilityTileListArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x2c .data
// linker-alias: gScriptBuiltinQueryUnitStatOrTileCoordinateArgumentFormatStorage gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x38 .data
// linker-alias: gScriptBuiltinGetSortedAiGridCoordinatesArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x40 .data
// linker-alias: gScriptBuiltinSortAiGridIndicesArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x48 .data
// linker-alias: gScriptBuiltinQueryAiGridCellArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x50 .data
// linker-alias: gScriptBuiltinBuildScoredAiTargetTileListArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x58 .data
// linker-alias: gScriptBuiltinBuildAiAbilityOriginTileListArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x60 .data
// linker-alias: gScriptBuiltinFindUnitDestinationTowardTileArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x6c .data
// linker-alias: gScriptBuiltinClassifyAiTileReachabilityArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x78 .data
// linker-alias: gScriptBuiltinBuildAiActionCandidatesForUnitsArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x80 .data
// linker-alias: gScriptBuiltinScoreAndSortAiActionCandidatesArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x84 .data
// linker-alias: gScriptBuiltinReadAiActionCandidateArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x88 .data
// linker-alias: gScriptBuiltinSelectAiActionAbilityAndPositionArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x90 .data
// linker-alias: gScriptBuiltinFindReachableAiGridDestinationArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0xa4 .data
// linker-alias: gScriptBuiltinSetAiCandidateFootprintRejectionArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0xb0 .data
// linker-alias: gScriptBuiltinSetAiSecondAbilitySelectionEnabledArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0xb8 .data
// linker-alias: gScriptBuiltinSetAiWorkingTileCoordinatesArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0xbc .data
// linker-alias: gScriptBuiltinGetAiWorkingTileCoordinatesArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0xc4 .data
// linker-alias: gScriptBuiltinSetAiWorkingUnitArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0xcc .data
// linker-alias: gScriptBuiltinSelectPairedAiAbilitiesAndPositionsArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0xd0 .data
// linker-alias: gScriptBuiltinSelectAiAbilityTargetPositionArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0xec .data
// linker-alias: gScriptBuiltinFindAiAbilityByFilterArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x100 .data
// linker-alias: gScriptBuiltinSelectAiMapObjectFreeAbilityPositionArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x104 .data
// linker-alias: gScriptBuiltinGetDirectionFromDeltaArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x118 .data
// linker-alias: gScriptBuiltinRemoveAiAbilityByKeyArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x120 .data
// linker-alias: gScriptBuiltinFindUnoccupiedAiAbilityTileArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x124 .data
// linker-alias: gScriptBuiltinFindAiDestinationByUnitDistanceArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x130 .data
// linker-alias: gScriptBuiltinPromoteAiActionCandidatesForUnitArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x138 .data
// linker-alias: gScriptBuiltinInvalidateAiActionCandidatesByFlagsArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x140 .data
// linker-alias: gScriptBuiltinFindDestinationNearTileArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x144 .data
// linker-alias: gScriptBuiltinSelectAiActionForTargetUnitArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x150 .data
// linker-alias: gScriptBuiltinSetAiReferenceComparisonCommandModeEnabledArgumentFormat gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat 0x164 .data

char gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat[360] =
    "%d%d" "\0\0\0\0"
    "%d" "\0\0"
    "%d%d%d" "\0\0"
    "%d" "\0\0"
    "%d%d" "\0\0\0\0"
    "%d" "\0\0"
    "%d" "\0\0"
    "%d" "\0\0"
    "%d%d%d%d%d" "\0\0"
    "%d%d" "\0\0\0\0"
    "%d%d%d" "\0\0"
    "%d%d" "\0\0\0\0"
    "%d%d%d" "\0\0"
    "%d%d%d" "\0\0"
    "%d%d%d%d" "\0\0\0\0"
    "%d%d%d%d" "\0\0\0\0"
    "%d%d" "\0\0\0\0"
    "%d" "\0\0"
    "%d" "\0\0"
    "%d%d%d" "\0\0"
    "%d%d%d%d%d%d%d%d" "\0\0\0\0"
    "%d%d%d%d" "\0\0\0\0"
    "%d%d" "\0\0\0\0"
    "%d" "\0\0"
    "%d%d" "\0\0\0\0"
    "%d%d" "\0\0\0\0"
    "%d" "\0\0"
    "%d%d%d%d%d%d%d%d%d%d%d%d" "\0\0\0\0"
    "%d%d%d%d%d%d%d%d" "\0\0\0\0"
    "%d" "\0\0"
    "%d%d%d%d%d%d%d%d" "\0\0\0\0"
    "%d%d" "\0\0\0\0"
    "%d" "\0\0"
    "%d%d%d%d" "\0\0\0\0"
    "%d%d%d" "\0\0"
    "%d%d" "\0\0\0\0"
    "%d" "\0\0"
    "%d%d%d%d" "\0\0\0\0"
    "%d%d%d%d%d%d%d%d%d" "\0\0"
    "%d";
