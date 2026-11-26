#include "types.h"

typedef struct {
    u8 pad0[0x144];
    s8 b144;
    s8 entryCount;
} MenuUnitCountAccess;

extern MenuUnitCountAccess gMenuUnitListRuntimeHeader;

s32 MenuUnitList_GetCount(void) {
    return gMenuUnitListRuntimeHeader.entryCount;
}
