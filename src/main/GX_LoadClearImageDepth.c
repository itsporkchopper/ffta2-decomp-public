#include "types.h"

extern s32 GXi_DmaId;
extern struct { u32 mode; u32 p4; u32 p8; u32 pc; u32 addr; } gGxTextureLoadState;
extern void MI_DmaCopy32Async(s32, u32, u32, u32, u32, u32);
extern void MIi_CpuCopy32(u32, u32, u32);

void GX_LoadClearImageDepth(u32 a, u32 b)
{
    u32 x = gGxTextureLoadState.addr;
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, a, x + 0x20000, b, 0, 0);
    } else {
        MIi_CpuCopy32(a, x + 0x20000, b);
    }
}
