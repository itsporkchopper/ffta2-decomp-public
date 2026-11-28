#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 w8;
    u32 wc;
    u8 pad10[0x140 - 0x10];
    u32 w140;
} G;

extern G gMenuUnitListRuntimeHeader;

u32 MenuUnitList_GetEntryNoticeTrigger(void) {
    return gMenuUnitListRuntimeHeader.w140;
}
