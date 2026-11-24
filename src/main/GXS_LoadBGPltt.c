#include "types.h"

extern s32 GXi_DmaId;
extern void MI_DmaCopy16(s32, u32, u32, u32);
extern void MIi_CpuCopy16(u32, u32, u32);

void GXS_LoadBGPltt(u32 src, u32 dst, u32 size)
{
    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, dst + 0x5000400, size);
        return;
    }
    MIi_CpuCopy16(src, dst + 0x5000400, size);
}
