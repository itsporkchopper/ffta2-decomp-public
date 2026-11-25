#include "types.h"

extern u8 *gClanPubWindow;
extern void UiObj_Destroy(u8 *p);

void ClanPub_DestroyIfClosed(void)
{
    u8 *p = gClanPubWindow;
    if (p == 0) {
        return;
    }
    if (((s32)(*(u32 *)(p + 0xa8) << 29)) >> 31 == 0) {
        return;
    }
    UiObj_Destroy(p);
}
