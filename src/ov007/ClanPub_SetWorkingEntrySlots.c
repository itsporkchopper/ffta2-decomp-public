#include "types.h"

extern u8 *gClanPubWindow;
extern void func_ov007_021342a4(u8 *s, s32 a, u32 b, u32 c, u32 d);

void ClanPub_SetWorkingEntrySlots(u32 sourceAddress, u32 slotCount)
{
    if (gClanPubWindow == 0) {
        return;
    }
    func_ov007_021342a4(gClanPubWindow, -1, sourceAddress, slotCount, 0);
}
