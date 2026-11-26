#include "types.h"

extern u8 *gClanPubWindow;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);

void ClanPub_CopySnapshot(u8 *snapshot)
{
    if (gClanPubWindow == 0 || snapshot == 0) {
        return;
    }
    MI_CpuFill8(snapshot, 0, 0x218);
    snapshot[0] = gClanPubWindow[0x83];
    *(s32 *)(snapshot + 4) = ((s32)(*(u32 *)(gClanPubWindow + 0xa8) << 27)) >> 31;
    MI_CpuCopy8(gClanPubWindow + 0xac, snapshot + 8, 0x20);
    MI_CpuCopy8(gClanPubWindow + 0xcc, snapshot + 0x28, 0x1f0);
}
