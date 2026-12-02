#include "menu_graphics_unit_resource.h"
s8 MenuGraphics_FindUnitTransferSlotIndex(void *unitKey)
{
    MenuGraphicsUnitTransferSlot *transferSlots;
    u8 i;
    if (unitKey == 0) return 0;
    i = 0;
    transferSlots = gMenuGraphicsUnitResourceState->resources.transferSlots;
    goto cond;
body:
    if (transferSlots[i].unitKey == unitKey) return i;
    i++;
cond:
    if (i < MENU_GRAPHICS_UNIT_TRANSFER_SLOT_COUNT) goto body;
    return -1;
}
