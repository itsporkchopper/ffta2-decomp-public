#include "types.h"

extern u8 *gClanPubWindow;
extern void ClanPub_SetEntrySlots(u8 *s, s32 a, u32 b, u32 c, u32 d);

void ClanPub_SetWorkingEntrySlots(u32 sourceAddress, u32 slotCount)
{
    if (gClanPubWindow == 0) {
        return;
    }
    ClanPub_SetEntrySlots(gClanPubWindow, -1, sourceAddress, slotCount, 0);
}
