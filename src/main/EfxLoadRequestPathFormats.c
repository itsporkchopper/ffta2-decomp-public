// Keep the original string addresses within the contiguous storage.
// linker-alias: gEfxEventLoadFileNameFormatStorage gEfxEventLoadPathPrefixStorage 0x10 .data
// linker-alias: gEfxMapCommonLoadPathPrefixStorage gEfxEventLoadPathPrefixStorage 0x1c .data
// linker-alias: gEfxMapCommonLoadFileNameFormatStorage gEfxEventLoadPathPrefixStorage 0x30 .data
// linker-alias: gEfxMagicLoadPathPrefixStorage gEfxEventLoadPathPrefixStorage 0x3c .data
// linker-alias: gEfxMagicLoadFileNameFormatStorage gEfxEventLoadPathPrefixStorage 0x4c .data
// linker-alias: gEfxTitleLoopLoadPathFormatStorage gEfxEventLoadPathPrefixStorage 0x58 .data
// linker-alias: gEfxTitleLoopLoadFileNameFormatStorage gEfxEventLoadPathPrefixStorage 0x70 .data

char gEfxEventLoadPathPrefixStorage[124] =
    "effect/event/e" "\0\0"
    "%03u.efx" "\0\0\0\0"
    "effect/map_common/a" "\0"
    "%03u.efx" "\0\0\0\0"
    "effect/magic/m" "\0\0"
    "%03u.efx" "\0\0\0\0"
    "effect/titleloop/%s/" "\0\0\0\0"
    "t%03u.efx";
