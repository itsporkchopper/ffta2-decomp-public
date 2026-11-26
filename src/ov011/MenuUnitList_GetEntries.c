#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 entries;
    u32 wc;
    u8 pad10[0x140 - 0x10];
    u32 w140;
} MenuUnitEntriesAccess;

extern MenuUnitEntriesAccess gMenuUnitListRuntimeHeader;

u32 MenuUnitList_GetEntries(void) {
    return gMenuUnitListRuntimeHeader.entries;
}
