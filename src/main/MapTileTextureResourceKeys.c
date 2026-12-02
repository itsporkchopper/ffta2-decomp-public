#include "types.h"

// Keep the original string addresses within the contiguous storage.
// linker-alias: gMapTileHighlightGeometryTextureNameStorage gMapTileHighlightTextureLookupNameStorage 0x14 .data
// linker-alias: gMapCursorTileTextureLookupNameStorage gMapTileHighlightTextureLookupNameStorage 0x28 .data
// linker-alias: gMapCursorTileGeometryTextureNameStorage gMapTileHighlightTextureLookupNameStorage 0x3c .data

u8 gMapTileHighlightTextureLookupNameStorage[80] =
    "bt_battle_status" "\0\0\0\0"
    "bt_battle_status" "\0\0\0\0"
    "bt_battle_status" "\0\0\0\0"
    "bt_battle_status";
