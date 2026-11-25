#include "types.h"
#pragma opt_propagation off

typedef struct {
    u8 pad0[0xd4];
    u32 slotValues[6];
} ClanPubIndexedEntrySlotAccess;
typedef struct {
    u8 pad0[0x82];
    volatile u8 entryCount; u8 selectedEntryIndex;
} ClanPubEntrySelectionAccess;
extern ClanPubEntrySelectionAccess *gClanPubWindow;

#pragma opt_strength_reduction off
u32 ClanPub_HasValueInOtherEntries(u32 slotValue)
{
    ClanPubIndexedEntrySlotAccess *entryAccess;
    s32 z;
    s32 i;
    s32 j;
    ClanPubEntrySelectionAccess *window;
    if (slotValue == 0) {
        return 0;
    }
    window = gClanPubWindow;
    if (window == 0) {
        return 0;
    }
    z = i = 0;
    goto ocond;
obody:
    if (i != window->selectedEntryIndex) {
        entryAccess = (ClanPubIndexedEntrySlotAccess *)((u8 *)window + i * 0x7c);
        j = z;
        goto icond;
ibody:
        if (slotValue == entryAccess->slotValues[j]) {
            return 1;
        }
        j++;
icond:
        if (j < 6) goto ibody;
    }
    i++;
ocond:
    if (i < window->entryCount) goto obody;
    return 0;
}
#pragma opt_strength_reduction reset

#pragma opt_propagation reset
