// Keep the original string addresses within the contiguous storage.
// linker-alias: gScriptBuiltinBButtonQueryArgumentFormat gScriptBuiltinAButtonQueryArgumentFormat 0x4 .data
// linker-alias: gScriptBuiltinGetMapDimensionsArgumentFormat gScriptBuiltinAButtonQueryArgumentFormat 0x8 .data
// linker-alias: gScriptBuiltinRequestProgramFileReplacementArgumentFormatStorage gScriptBuiltinAButtonQueryArgumentFormat 0x10 .data
// linker-alias: gScriptBuiltinMenuCueArgumentFormat gScriptBuiltinAButtonQueryArgumentFormat 0x14 .data
// linker-alias: gScriptBuiltinSoundEfxArgumentFormat gScriptBuiltinAButtonQueryArgumentFormat 0x18 .data
// linker-alias: gScriptBuiltinDiscardFiveArgumentsFormat gScriptBuiltinAButtonQueryArgumentFormat 0x20 .data
// linker-alias: gScriptBuiltinDiscardFourArgumentsAndReturnZeroFormat gScriptBuiltinAButtonQueryArgumentFormat 0x2c .data
// linker-alias: gScriptBuiltinReadSaveFlagArgumentFormat gScriptBuiltinAButtonQueryArgumentFormat 0x38 .data
// linker-alias: gScriptBuiltinWriteSaveFlagArgumentFormat gScriptBuiltinAButtonQueryArgumentFormat 0x3c .data
// linker-alias: gScriptBuiltinReadSavedByteArgumentFormat gScriptBuiltinAButtonQueryArgumentFormat 0x44 .data
// linker-alias: gScriptBuiltinWriteSavedByteArgumentFormat gScriptBuiltinAButtonQueryArgumentFormat 0x48 .data
// linker-alias: gScriptBuiltinFunctionTaskEnableArgumentFormat gScriptBuiltinAButtonQueryArgumentFormat 0x50 .data
// linker-alias: gScriptBuiltinGetUnitEventTemplatePropertyArgumentFormat gScriptBuiltinAButtonQueryArgumentFormat 0x58 .data
// linker-alias: gScriptBuiltinSetSecondarySaveBitEightArgumentFormatStorage gScriptBuiltinAButtonQueryArgumentFormat 0x60 .data
// linker-alias: gScriptBuiltinDiscardArgumentAndReturnZeroFormat gScriptBuiltinAButtonQueryArgumentFormat 0x64 .data

char gScriptBuiltinAButtonQueryArgumentFormat[104] =
    "%d" "\0\0"
    "%d" "\0\0"
    "%d%d" "\0\0\0\0"
    "%d" "\0\0"
    "%d" "\0\0"
    "%d%d" "\0\0\0\0"
    "%d%d%d%d%d" "\0\0"
    "%d%d%d%d" "\0\0\0\0"
    "%d" "\0\0"
    "%d%d" "\0\0\0\0"
    "%d" "\0\0"
    "%d%d" "\0\0\0\0"
    "%d%d" "\0\0\0\0"
    "%d%d" "\0\0\0\0"
    "%d" "\0\0"
    "%d";
