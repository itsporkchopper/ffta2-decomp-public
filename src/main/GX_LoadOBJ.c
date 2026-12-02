#include "types.h"
extern s32 GXi_DmaId;
extern void MI_DmaCopy32(s32 h, u32 a, u32 b, u32 size);
extern void MIi_CpuCopy32(u32 a, u32 b, u32 c);
#pragma opt_propagation off
void GX_LoadOBJ(u32 source, u32 offset, u32 byteCount)
{
    u32 base = 0x6400000;
    if (GXi_DmaId != -1 && byteCount > 0x30) {
        MI_DmaCopy32(GXi_DmaId, source, base + offset, byteCount);
        return;
    }
    MIi_CpuCopy32(source, base + offset, byteCount);
}
