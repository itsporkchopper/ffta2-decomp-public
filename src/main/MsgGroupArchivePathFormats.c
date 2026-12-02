#include "types.h"

// Keep the original string addresses within the contiguous storage.
// linker-alias: gMsgPakPathFmt gMsgRomIndexPathFmt 0x24 .data
// linker-alias: gMsgGroupPakPathFmt gMsgRomIndexPathFmt 0x44 .data

u8 gMsgRomIndexPathFmt[100] =
    "system/rom/JD_message_rom_%d.idx" "\0\0\0\0"
    "system/rom/JD_message_%d.pak" "\0\0\0\0"
    "system/rom/JD_message_%d.pak";
