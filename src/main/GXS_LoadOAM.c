#include "types.h"
extern s32 GXi_DmaId;
extern void MI_DmaCopy32(s32 h, u32 source, u32 destination, u32 size);
extern void MIi_CpuCopy32(u32 a, u32 b, u32 c);
void GXS_LoadOAM(u32 source, u32 b, u32 n)
{
    if (GXi_DmaId != -1 && n > 0x30) {
        MI_DmaCopy32(GXi_DmaId, source, b + 0x7000400, n);
        return;
    }
    MIi_CpuCopy32(source, b + 0x7000400, n);
}
