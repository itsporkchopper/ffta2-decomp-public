#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 w8;
    u32 extraEntry;
    u8 pad10[0x140 - 0x10];
    u32 w140;
} MenuUnitExtraEntryAccess;

extern MenuUnitExtraEntryAccess gMenuUnitListRuntimeHeader;

u32 MenuUnitList_GetExtraEntry(void) {
    return gMenuUnitListRuntimeHeader.extraEntry;
}
