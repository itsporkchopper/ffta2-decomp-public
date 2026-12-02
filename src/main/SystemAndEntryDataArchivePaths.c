#include "types.h"

// Keep the original string addresses within the contiguous storage.
// linker-alias: gSystemDataRomIndexPath gSystemDataPakPath 0x18 .data
// linker-alias: gEntryDataRomIndexPath gSystemDataPakPath 0x34 .data
// linker-alias: gEntryDataPakPath gSystemDataPakPath 0x54 .data

u8 gSystemDataPakPath[112] =
    "system/rom/sysdata.pak" "\0\0"
    "system/rom/sysdata_rom.idx" "\0\0"
    "system/rom/entrydata_rom.idx" "\0\0\0\0"
    "system/rom/entrydata.pak";
