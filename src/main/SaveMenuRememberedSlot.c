#include "types.h"

struct {
    s8 index;
    u8 padding[3];
} gSaveMenuRememberedSlotIndexStorage = {-1, {0, 0, 0}};

s32 SaveMenu_GetRememberedSlotIndex(void)
{
    return gSaveMenuRememberedSlotIndexStorage.index;
}

void SaveMenu_SetRememberedSlotIndex(s32 slotIndex)
{
    gSaveMenuRememberedSlotIndexStorage.index = slotIndex;
}
