#include "types.h"

extern u8 *gClanPubWindow;
extern void UiObj_Destroy(u8 *p);

void ClanPub_DestroyIfClosed(void)
{
    u8 *window = gClanPubWindow;
    if (window == 0) {
        return;
    }
    if (((s32)(*(u32 *)(window + 0xa8) << 29)) >> 31 == 0) {
        return;
    }
    UiObj_Destroy(window);
}
