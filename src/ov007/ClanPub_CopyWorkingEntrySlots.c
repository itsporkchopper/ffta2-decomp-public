#include "types.h"

typedef struct {
    u8 pad[0xa8];
    s32 b0 : 1;
    s32 alternateCloseResult : 1;
    s32 closed : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    s32 b6 : 1;
    s32 refreshWorkingEntryPending : 1;
} ClanPubWorkingEntryRefreshAccess;
extern ClanPubWorkingEntryRefreshAccess *gClanPubWindow;
extern u32 func_ov007_02134378(ClanPubWorkingEntryRefreshAccess *s, s32 a, u32 b, u32 c);
extern void *func_ov007_02133f48(ClanPubWorkingEntryRefreshAccess *s);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);

u32 ClanPub_CopyWorkingEntrySlots(u32 destinationAddress, u32 maxSlots)
{
    u32 slotCount = func_ov007_02134378(gClanPubWindow, -1, destinationAddress, maxSlots);
    if (gClanPubWindow->refreshWorkingEntryPending) {
        void *selectedEntry = func_ov007_02133f48(gClanPubWindow);
        MI_CpuCopy8(selectedEntry, (u8 *)gClanPubWindow + 0xac, 0x20);
        gClanPubWindow->refreshWorkingEntryPending = 0;
    }
    return slotCount;
}
