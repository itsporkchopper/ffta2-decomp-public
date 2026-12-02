#ifndef FFTA2_WIRELESS_FOUND_PARENTS_H
#define FFTA2_WIRELESS_FOUND_PARENTS_H

#include "types.h"

typedef struct {
    u32 prefixWord;
    u8 bssid[6];
    u8 remainingBytes[0xb6];
} WirelessFoundParentRecord;

enum { WIRELESS_FOUND_PARENT_CAPACITY = 20 };

extern WirelessFoundParentRecord gWirelessFoundParents[WIRELESS_FOUND_PARENT_CAPACITY];

#endif
