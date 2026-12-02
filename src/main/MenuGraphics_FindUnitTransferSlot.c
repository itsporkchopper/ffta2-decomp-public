#include "menu_graphics_unit_resource.h"
MenuGraphicsUnitTransferSlot *MenuGraphics_FindUnitTransferSlot(void *unitKey)
{
    MenuGraphicsUnitTransferSlot *transferSlots;
    s32 i;
    if (unitKey == 0) return 0;
    i = 0;
    transferSlots = gMenuGraphicsUnitResourceState->resources.transferSlots;
    goto cond;
body:
    if (transferSlots[i].unitKey == unitKey) return &transferSlots[i];
    i++;
cond:
    if (i < MENU_GRAPHICS_UNIT_TRANSFER_SLOT_COUNT) goto body;
    return 0;
}
