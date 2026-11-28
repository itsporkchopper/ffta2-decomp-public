#include "types.h"

typedef struct {
    u8 pad[0x78];
    u32 p0 : 10;
    u32 busy : 1;
    s32 id : 8;
    u32 rest : 13;
    u8 pad2[0x44];
} UiObjectPoolSlotAccess;

extern struct { u32 pad; UiObjectPoolSlotAccess *objectPool; } gUiObjectPoolAndSavedRenderCounters;

UiObjectPoolSlotAccess *UiObj_ReservePoolSlot(void)
{
    UiObjectPoolSlotAccess *slot = gUiObjectPoolAndSavedRenderCounters.objectPool;
    s32 poolSlotIndex = 0;
    goto cond;
body:
    if (slot->busy == 0 && slot->id == 0) {
        poolSlotIndex++;
        slot->id = poolSlotIndex;
        return slot;
    }
    poolSlotIndex++;
    slot++;
cond:
    if (poolSlotIndex < 0x1c) goto body;
    return 0;
}
