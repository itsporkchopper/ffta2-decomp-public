#include "types.h"

typedef struct ClanPubEntrySlotView {
    u16 id;
    u8 pad2[2];
    u8 nonzeroSlotCount;
    u8 f5;
    u8 pad6[2];
    u32 slotValues[6];
} ClanPubEntrySlotView;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void ClanPub_AssociateSlotObjectsWithEntry(u32 id, u32 *p, u32 n);
extern void ClanPub_UpdateEntryEvaluation(u8 *a, s32 idx);

void ClanPub_SetEntrySlots(u8 *window, s32 entryIndex, u32 *src, s32 requestedSlotCount, s32 flag)
{
    ClanPubEntrySlotView *entry;
    u32 v;
    s32 slotIndex;
    if (window == 0) {
        return;
    }
    if (entryIndex == -1) {
        entry = (ClanPubEntrySlotView *)(window + 0xac);
    } else {
        entry = (ClanPubEntrySlotView *)(window + 0xcc + entryIndex * 0x7c);
    }
    if (entry->id == 0) {
        return;
    }
    entry->nonzeroSlotCount = 0;
    MI_CpuFill8(entry->slotValues, 0, 0x18);
    slotIndex = 0;
    goto cond;
body:
    if (slotIndex >= 6) {
        goto end;
    }
    entry->slotValues[slotIndex] = src[slotIndex];
    if (src[slotIndex] != 0) {
        entry->nonzeroSlotCount++;
    }
    slotIndex++;
cond:
    if (slotIndex < requestedSlotCount) goto body;
end:
    if (entryIndex >= 0 && entry->nonzeroSlotCount != 0) {
        ClanPub_AssociateSlotObjectsWithEntry(entry->id, entry->slotValues, 6);
    }
    if (flag == 0) {
        return;
    }
    if (entryIndex < 0) {
        return;
    }
    ClanPub_UpdateEntryEvaluation(window, entryIndex);
}
