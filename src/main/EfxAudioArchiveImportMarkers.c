#include "types.h"

// linker-alias: gEfxAudioEventArchiveSkipTag gEfxAudioCommonArchiveSkipTag 0x10 .data
// linker-alias: gEfxAudioSumnArchiveSkipTag gEfxAudioCommonArchiveSkipTag 0x18 .data

u8 gEfxAudioCommonArchiveSkipTag[32] =
    "_common.sdat" "\0\0\0\0"
    "event_" "\0\0"
    "sumn_";
