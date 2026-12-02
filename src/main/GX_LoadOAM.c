#include "types.h"
extern s32 GXi_DmaId;
extern void MI_DmaCopy32(s32 h, u32 a, u32 b, u32 size);
extern void MIi_CpuCopy32(u32 a, u32 b, u32 c);
void GX_LoadOAM(u32 source, u32 offset, u32 byteCount)
{
    if (GXi_DmaId != -1 && byteCount > 0x30) {
        MI_DmaCopy32(GXi_DmaId, source, offset + 0x7000000, byteCount);
        return;
    }
    MIi_CpuCopy32(source, offset + 0x7000000, byteCount);
}
