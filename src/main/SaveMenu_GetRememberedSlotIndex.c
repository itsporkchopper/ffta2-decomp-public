#include "types.h"

extern s8 gSaveMenuRememberedSlotIndexStorage;

s32 SaveMenu_GetRememberedSlotIndex(void)
{
    return gSaveMenuRememberedSlotIndexStorage;
}
