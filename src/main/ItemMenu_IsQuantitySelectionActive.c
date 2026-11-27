#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 *f8;
    u32 fc;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 pad13;
    u32 f14;
    u32 pad18;
    u32 pad1c;
    u32 f20;
    u32 f24;
    u32 f28;
} G;

extern G gItemMenuControlStateStorage;

BOOL ItemMenu_IsQuantitySelectionActive(void)
{
    u32 v = gItemMenuControlStateStorage.f8[0];
    if (v != 2 && v != 3 && v != 4) goto no;
    return 1;
no:
    return 0;
}
