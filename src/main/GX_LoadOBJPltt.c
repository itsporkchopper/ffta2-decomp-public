#include "types.h"
extern s32 GXi_DmaId;
extern void MI_DmaCopy16(s32 h, u32 a, u32 b, u32 size);
extern void MIi_CpuCopy16(u32 a, u32 b, u32 c);
void GX_LoadOBJPltt(u32 source, u32 offset, u32 byteCount)
{
    if (GXi_DmaId != -1 && byteCount > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, source, offset + 0x5000200, byteCount);
        return;
    }
    MIi_CpuCopy16(source, offset + 0x5000200, byteCount);
}
