// Keep the original string addresses within the contiguous storage.
// linker-alias: gEfxWorldMapCommonResourceReadPathFormatStorage gEfxCommonResourceReadFilePathStorage 0x18 .data
// linker-alias: gEfxAuctionCommonResourceReadPathFormatStorage gEfxCommonResourceReadFilePathStorage 0x3c .data
// linker-alias: gEfxTitleCommonResourceReadFilePathStorage gEfxCommonResourceReadFilePathStorage 0x60 .data

char gEfxCommonResourceReadFilePathStorage[128] =
    "effect/common/c_all.efx" "\0"
    "effect/common/%s/c_all_worldmap.efx" "\0"
    "effect/common/%s/c_all_auction.efx" "\0\0"
    "effect/common/c_all_title.efx";
