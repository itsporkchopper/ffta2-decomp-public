#include "types.h"

extern u8 *gClanPubWindow;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);

void ClanPub_CopySnapshot(u8 *out)
{
    if (gClanPubWindow == 0 || out == 0) {
        return;
    }
    MI_CpuFill8(out, 0, 0x218);
    out[0] = gClanPubWindow[0x83];
    *(s32 *)(out + 4) = ((s32)(*(u32 *)(gClanPubWindow + 0xa8) << 27)) >> 31;
    MI_CpuCopy8(gClanPubWindow + 0xac, out + 8, 0x20);
    MI_CpuCopy8(gClanPubWindow + 0xcc, out + 0x28, 0x1f0);
}
