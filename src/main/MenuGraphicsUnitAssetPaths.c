#include "types.h"

// linker-alias: gMenuSubResPosLoadPathFmt gAtlPakPath 0x18 .data
// linker-alias: gAtlRomIndexPath gAtlPakPath 0x38 .data

char gAtlPakPath[84] =
    "menu/atl_rom/atl.pak" "\0\0\0\0"
    "menu/nc_rom/%s/SubResPos.bin" "\0\0\0\0"
    "menu/atl_rom/atl_rom.idx";
