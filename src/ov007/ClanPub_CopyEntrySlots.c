#include "clan_pub.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern ClanPubEntry *ClanPub_GetSelectedEntry(ClanPubWindow *window);

u8 ClanPub_CopyEntrySlots(ClanPubWindow *window, s32 entrySelector, u32 *dst, s32 requestedSlotCount)
{
    ClanPubEntryPrefix *entry;
    ClanPubEntry *selectedEntry;
    s32 slotIndex;
    if (window == 0) {
        return 0;
    }
    if (entrySelector >= window->entryCount) {
        return 0;
    }
    MI_CpuFill8(dst, 0, requestedSlotCount * 4);
    if (entrySelector == -1) {
        entry = &window->workingEntry;
    } else {
        selectedEntry = ClanPub_GetSelectedEntry(window);
        if (selectedEntry == 0) {
            return 0;
        }
        entry = &selectedEntry->prefix;
    }
    slotIndex = 0;
    goto cond;
body:
    if (slotIndex >= CLAN_PUB_SLOT_COUNT) {
        goto end;
    }
    dst[slotIndex] = entry->slotUnits[slotIndex];
    slotIndex++;
cond:
    if (slotIndex < requestedSlotCount) goto body;
end:
    return entry->nonzeroSlotCount;
}
