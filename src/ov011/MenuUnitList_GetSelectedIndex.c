#include "types.h"

typedef struct {
    u8 pad0[0x144];
    s8 selectedEntryIndex;
    s8 b145;
} MenuUnitSelectionAccess;

extern MenuUnitSelectionAccess gMenuUnitListRuntimeHeader;

s32 MenuUnitList_GetSelectedIndex(void) {
    return gMenuUnitListRuntimeHeader.selectedEntryIndex;
}
