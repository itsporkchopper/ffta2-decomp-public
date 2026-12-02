// Keep the original string addresses within the contiguous storage.
// linker-alias: gEfxEventResourcePathPrefix gEfxCommonAllResourceFilePath 0x18 .data
// linker-alias: gEfxEventResourceFilenameFormat gEfxCommonAllResourceFilePath 0x28 .data
// linker-alias: gEfxMapCommonResourcePathPrefix gEfxCommonAllResourceFilePath 0x34 .data
// linker-alias: gEfxMapCommonResourceFilenameFormat gEfxCommonAllResourceFilePath 0x48 .data
// linker-alias: gEfxMagicResourcePathPrefix gEfxCommonAllResourceFilePath 0x54 .data
// linker-alias: gEfxMagicResourceFilenameFormat gEfxCommonAllResourceFilePath 0x64 .data
// linker-alias: gEfxWorldMapCommonResourcePathFormat gEfxCommonAllResourceFilePath 0x70 .data
// linker-alias: gEfxAuctionCommonResourcePathFormat gEfxCommonAllResourceFilePath 0x94 .data
// linker-alias: gEfxTitleCommonResourceFilePath gEfxCommonAllResourceFilePath 0xb8 .data
// linker-alias: gEfxLocalizedTitleLoopDirectoryFormat gEfxCommonAllResourceFilePath 0xd8 .data
// linker-alias: gEfxTitleLoopSizeQueryFileNameFormatStorage gEfxCommonAllResourceFilePath 0xf0 .data

char gEfxCommonAllResourceFilePath[252] =
    "effect/common/c_all.efx" "\0"
    "effect/event/e" "\0\0"
    "%03u.efx" "\0\0\0\0"
    "effect/map_common/a" "\0"
    "%03u.efx" "\0\0\0\0"
    "effect/magic/m" "\0\0"
    "%03u.efx" "\0\0\0\0"
    "effect/common/%s/c_all_worldmap.efx" "\0"
    "effect/common/%s/c_all_auction.efx" "\0\0"
    "effect/common/c_all_title.efx" "\0\0\0"
    "effect/titleloop/%s/" "\0\0\0\0"
    "t%03u.efx";
