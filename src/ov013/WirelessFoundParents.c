#include "wireless_found_parents.h"

// linker-alias: gWirelessFoundParentBssidByte0 gWirelessFoundParents 0x4 .bss
// linker-alias: gWirelessFoundParentBssidByte1 gWirelessFoundParents 0x5 .bss
// linker-alias: gWirelessFoundParentBssidByte2 gWirelessFoundParents 0x6 .bss
// linker-alias: gWirelessFoundParentBssidByte3 gWirelessFoundParents 0x7 .bss
// linker-alias: gWirelessFoundParentBssidByte4 gWirelessFoundParents 0x8 .bss
// linker-alias: gWirelessFoundParentBssidByte5 gWirelessFoundParents 0x9 .bss
// linker-alias: gWirelessFoundParentsAfterFirstBssid gWirelessFoundParents 0xa .bss

WirelessFoundParentRecord gWirelessFoundParents[WIRELESS_FOUND_PARENT_CAPACITY] = {0};
