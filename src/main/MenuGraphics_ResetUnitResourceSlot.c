#include "menu_graphics_unit_resource.h"
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
void MenuGraphics_ResetUnitResourceSlot(MenuGraphicsUnitAnimationSlot *slot)
{
    s32 i;
    switch (slot->resourceLoadState) {
    case 2:
        i = 0;
        goto cond;
body:
        if (gMenuGraphicsUnitResourceState->retiredReads[i].fileEntry == 0) {
            gMenuGraphicsUnitResourceState->retiredReads[i].fileEntry = slot->fileEntry;
            gMenuGraphicsUnitResourceState->retiredReads[i].readBuffer = slot->readBuffer;
            break;
        }
        i++;
cond:
        if (i < 0x18) goto body;
        break;
    case 0:
    case 1:
    case 3:
        break;
    }
    MI_CpuFill8(slot, 0, 0x520);
}
