#include "types.h"

typedef struct {
    u8 pad[0x7c];
} ClanPubEntryStrideStorage;
typedef struct {
    u8 pad0[0x80];
    u16 windowId;
    u8 entryCount, selectedEntryIndex;
    u8 pad1[0xcc - 0x84];
    ClanPubEntryStrideStorage entryRecords[1];
} ClanPubEntryListAccess;
extern ClanPubEntryListAccess *gClanPubWindow;
extern void MI_CpuCopy8(void *src, void *dst, u32 n);

#pragma opt_strength_reduction off
u8 ClanPub_CopyEntryPrefixes(u32 id, u8 *dst, s32 max)
{
    s32 i = 0;
    if (gClanPubWindow != 0 && gClanPubWindow->windowId == id) {
        goto cond;
body:
        if (i >= max) {
            goto done;
        }
        MI_CpuCopy8(&gClanPubWindow->entryRecords[i], dst + i * 0x20, 0x20);
        i++;
cond:
        if (i < gClanPubWindow->entryCount) goto body;
    }
done:
    return i;
}
#pragma opt_strength_reduction reset
