#include "item_data.h"

BOOL ItemData_UsesDelayedMovementTransitionEffect(s32 itemId)
{
    return ItemData_GetRecord(itemId)->unk_12 == 0x44;
}
