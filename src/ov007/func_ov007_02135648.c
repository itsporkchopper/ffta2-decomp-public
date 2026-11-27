#include "types.h"

extern u8 *gClanPubWindow;
extern void ClanPub_ApplyEntrySlotAssociations(u8 *p, u32 v);

void func_ov007_02135648(void)
{
    if (gClanPubWindow == 0) {
        return;
    }
    ClanPub_ApplyEntrySlotAssociations(gClanPubWindow, 0);
    *(u32 *)(gClanPubWindow + 0xa8) |= 0x100;
}
