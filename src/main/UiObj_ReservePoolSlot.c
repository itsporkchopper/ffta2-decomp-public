#include "ui_object.h"

extern struct { u32 pad; UiObjPoolSlot *objectPool; } gUiObjectPoolAndSavedRenderCounters;

UiObjPoolSlot *UiObj_ReservePoolSlot(void)
{
    UiObjPoolSlot *slot = gUiObjectPoolAndSavedRenderCounters.objectPool;
    s32 poolSlotIndex = 0;
    goto cond;
body:
    if (slot->object.pooledSlotInUse == 0 && slot->object.poolSlotIdSigned == 0) {
        poolSlotIndex++;
        slot->object.poolSlotIdSigned = poolSlotIndex;
        return slot;
    }
    poolSlotIndex++;
    slot++;
cond:
    if (poolSlotIndex < 0x1c) goto body;
    return 0;
}
