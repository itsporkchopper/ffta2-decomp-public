#include "clan_pub.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void ClanPub_AssociateSlotObjectsWithEntry(u32 entryId, u32 *slotObjects, u32 n);
extern void ClanPub_UpdateEntryEvaluation(ClanPubWindow *window, s32 idx);

void ClanPub_SetEntrySlots(ClanPubWindow *window, s32 entryIndex, u32 *src, s32 requestedSlotCount, s32 updateEvaluation)
{
    ClanPubEntryPrefix *entry;
    u32 v;
    s32 slotIndex;
    if (window == 0) {
        return;
    }
    if (entryIndex == -1) {
        entry = &window->workingEntry;
    } else {
        entry = &window->entries[entryIndex].prefix;
    }
    if (entry->entryId == 0) {
        return;
    }
    entry->nonzeroSlotCount = 0;
    MI_CpuFill8(entry->slotUnits, 0, sizeof(entry->slotUnits));
    slotIndex = 0;
    goto cond;
body:
    if (slotIndex >= CLAN_PUB_SLOT_COUNT) {
        goto end;
    }
    entry->slotUnits[slotIndex] = src[slotIndex];
    if (src[slotIndex] != 0) {
        entry->nonzeroSlotCount++;
    }
    slotIndex++;
cond:
    if (slotIndex < requestedSlotCount) goto body;
end:
    if (entryIndex >= 0 && entry->nonzeroSlotCount != 0) {
        ClanPub_AssociateSlotObjectsWithEntry(entry->entryId, entry->slotUnits, CLAN_PUB_SLOT_COUNT);
    }
    if (updateEvaluation == 0) {
        return;
    }
    if (entryIndex < 0) {
        return;
    }
    ClanPub_UpdateEntryEvaluation(window, entryIndex);
}
