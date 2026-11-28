#include "types.h"

extern u8 *gClanPubWindow;
extern void ClanPub_SetState(u8 *p, u32 v);

void ClanPub_RequestEntryHeaderCloseFromStateThree(void)
{
    u8 *p = gClanPubWindow;
    if (p == 0) {
        return;
    }
    if (p[0x7c] != 3) {
        return;
    }
    ClanPub_SetState(p, 0xb);
}
