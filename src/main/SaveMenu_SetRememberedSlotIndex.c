#include "types.h"

extern s8 gSaveMenuRememberedSlotIndexStorage;

void SaveMenu_SetRememberedSlotIndex(s32 v)
{
    gSaveMenuRememberedSlotIndexStorage = v;
}
