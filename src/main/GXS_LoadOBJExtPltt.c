#include "types.h"
extern s32 GXi_DmaId;
extern void MI_DmaCopy32Async(s32 h, u32 a, u32 b, u32 c, u32 d, u32 e);
extern void MIi_CpuCopy32(u32 a, u32 b, u32 c);
void GXS_LoadOBJExtPltt(u32 a, u32 b, u32 c)
{
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, a, b + 0x68a0000, c, 0, 0);
        return;
    }
    MIi_CpuCopy32(a, b + 0x68a0000, c);
}
