#include "types.h"
extern s32 GXi_DmaId;
extern void MI_DmaCopy16(s32 h, u32 a, u32 b, u32 c);
extern void MIi_CpuCopy16(u32 a, u32 b, u32 c);
void GXS_LoadOBJPltt(u32 a, u32 b, u32 c)
{
    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, b + 0x5000600, c);
        return;
    }
    MIi_CpuCopy16(a, b + 0x5000600, c);
}
