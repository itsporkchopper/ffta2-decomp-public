#include "menu_graphics_unit_resource.h"
void MenuGraphics_ReleaseUnitTransferSlot(void *unitKey)
{
    MenuGraphicsUnitTransferSlot *transferSlots;
    u8 i;
    i = 0;
    transferSlots = gMenuGraphicsUnitResourceState->resources.transferSlots;
    goto cond;
body:
    if (transferSlots[i].unitKey == unitKey) {
        transferSlots[i].reserved = 0;
        gMenuGraphicsUnitResourceState->resources.transferSlots[i].unitKey = 0;
        return;
    }
    i++;
cond:
    if (i < MENU_GRAPHICS_UNIT_TRANSFER_SLOT_COUNT) goto body;
}
