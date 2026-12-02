#include "types.h"

// Keep the original string addresses within the contiguous storage.
// linker-alias: gFileEntryPcIndexReadPath gFileEntryPcIndexSizePath 0x10 .data
// linker-alias: gFileEntryEffectTableSizePath gFileEntryPcIndexSizePath 0x20 .data
// linker-alias: gFileEntryEffectTableReadPath gFileEntryPcIndexSizePath 0x38 .data
// linker-alias: gFileEntryPcArchiveOpenPath gFileEntryPcIndexSizePath 0x50 .data

u8 gFileEntryPcIndexSizePath[96] =
    "master/pc.idx" "\0\0\0"
    "master/pc.idx" "\0\0\0"
    "master/effect_file.bin" "\0\0"
    "master/effect_file.bin" "\0\0"
    "master/pc.bin";
