#include "types.h"

// linker-alias: gWirelessWmWorkBytes51cTo55c gWirelessWmWorkStorage 0x51c .bss
// linker-alias: gWirelessWmWorkBytes55cTo57c gWirelessWmWorkStorage 0x55c .bss
// linker-alias: gWirelessWmWorkBytes57cToEnd gWirelessWmWorkStorage 0x57c .bss
__declspec(align(32)) u8 gWirelessWmWorkStorage[0xf00];
