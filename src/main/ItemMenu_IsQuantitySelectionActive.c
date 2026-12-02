#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 *listState;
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
} ItemMenuControlAccess;

extern ItemMenuControlAccess gItemMenuControlStateStorage;

BOOL ItemMenu_IsQuantitySelectionActive(void)
{
    u32 interactionState = gItemMenuControlStateStorage.listState[0];
    if (interactionState != 2 && interactionState != 3 && interactionState != 4) goto no;
    return 1;
no:
    return 0;
}
