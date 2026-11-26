#include "types.h"

typedef struct {
    u8 pad0[0x144];
    s8 b144;
    s8 b145;
} G;

extern G gMenuUnitListRuntimeHeader;

s32 MenuUnitList_GetSelectedIndex(void) {
    return gMenuUnitListRuntimeHeader.b144;
}
