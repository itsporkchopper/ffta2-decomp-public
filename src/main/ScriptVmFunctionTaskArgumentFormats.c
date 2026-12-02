// Keep the original string addresses within the contiguous storage.
// linker-alias: gScriptBuiltinAbsArgumentFormat gScriptFunctionTaskEmptyArgumentFormat 0x4 .data
// linker-alias: gScriptBuiltinSqrtArgumentFormat gScriptFunctionTaskEmptyArgumentFormat 0x8 .data
// linker-alias: gScriptBuiltinWaitFramesArgumentFormat gScriptFunctionTaskEmptyArgumentFormat 0xc .data
// linker-alias: gScriptBuiltinDiscardArgumentFormat gScriptFunctionTaskEmptyArgumentFormat 0x10 .data

char gScriptFunctionTaskEmptyArgumentFormat[20] =
    "" "\0\0\0\0"
    "%d" "\0\0"
    "%f" "\0\0"
    "%d" "\0\0"
    "%d";
