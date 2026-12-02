#include "types.h"

// Keep the original string addresses within the contiguous storage.
// linker-alias: gUnitSstRomIndexPath gUnitCgRomIndexPath 0x20 .data
// linker-alias: gNaUnitAnimTablePath gUnitCgRomIndexPath 0x44 .data
// linker-alias: gUnitSstPakPath gUnitCgRomIndexPath 0x60 .data
// linker-alias: gUnitCgPakPath gUnitCgRomIndexPath 0x7c .data

u8 gUnitCgRomIndexPath[148] =
    "char/rom/rom_idx/UnitCg.rom_idx" "\0"
    "char/rom/rom_idx/UnitSst.rom_idx" "\0\0\0\0"
    "char/NaUnitAnimTable.bin" "\0\0\0\0"
    "char/rom/pak/UnitSst.pak" "\0\0\0\0"
    "char/rom/pak/UnitCg.pak";
