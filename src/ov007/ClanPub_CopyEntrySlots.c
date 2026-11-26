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
extern ClanPubEntrySlotView *ClanPub_GetSelectedEntry(u8 *a);

u8 ClanPub_CopyEntrySlots(u8 *window, s32 entrySelector, u32 *dst, s32 requestedSlotCount)
{
    ClanPubEntrySlotView *entry;
    s32 slotIndex;
    if (window == 0) {
        return 0;
    }
    if (entrySelector >= window[0x82]) {
        return 0;
    }
    MI_CpuFill8(dst, 0, requestedSlotCount * 4);
    if (entrySelector == -1) {
        entry = (ClanPubEntrySlotView *)(window + 0xac);
    } else {
        entry = ClanPub_GetSelectedEntry(window);
        if (entry == 0) {
            return 0;
        }
    }
    slotIndex = 0;
    goto cond;
body:
    if (slotIndex >= 6) {
        goto end;
    }
    dst[slotIndex] = entry->slotValues[slotIndex];
    slotIndex++;
cond:
    if (slotIndex < requestedSlotCount) goto body;
end:
    return entry->nonzeroSlotCount;
}
