#include "types.h"

// Keep the original string addresses within the contiguous storage.
// linker-alias: gEventMidiPakPath gBgmStreamPathFmt 0x14 .data

u8 gBgmStreamPathFmt[48] =
    "strm/bgm%02d.bin" "\0\0\0\0"
    "sound/event/event_midi.pak";
