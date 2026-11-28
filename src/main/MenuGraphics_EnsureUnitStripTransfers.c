#include "types.h"
extern s32 MenuGraphics_IsUnitResourceKeyReserved(void *unit);
extern void MenuGraphics_ReserveAndQueueUnitResourceTransfers(void *unit);
void MenuGraphics_EnsureUnitStripTransfers(void **stripUnits)
{
    u8 stripSlotIndex;
    stripSlotIndex = 0;
    goto cond;
body:
    if (stripUnits[stripSlotIndex] != 0) {
        if (MenuGraphics_IsUnitResourceKeyReserved(stripUnits[stripSlotIndex]) == 0) MenuGraphics_ReserveAndQueueUnitResourceTransfers(stripUnits[stripSlotIndex]);
    }
    stripSlotIndex++;
cond:
    if (stripSlotIndex < 9) goto body;
}
