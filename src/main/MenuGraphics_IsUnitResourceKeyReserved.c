#include "menu_graphics_unit_resource.h"
s32 MenuGraphics_IsUnitResourceKeyReserved(u32 unitKey)
{
    MenuGraphicsUnitTransferSlot *transferSlots;
    u8 i;
    i = 0;
    transferSlots = gMenuGraphicsUnitResourceState->resources.transferSlots;
    goto cond;
body:
    if (transferSlots[i].reserved == 1 && (u32)transferSlots[i].unitKey == unitKey) return 1;
    i++;
cond:
    if (i < MENU_GRAPHICS_UNIT_TRANSFER_SLOT_COUNT) goto body;
    return 0;
}
