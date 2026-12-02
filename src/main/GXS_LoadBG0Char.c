#include "types.h"
extern s32 GXi_DmaId;
extern void MI_DmaCopy32(s32 h, u32 source, u32 destination, u32 size);
extern void MIi_CpuCopy32(u32 a, u32 b, u32 c);
extern u32 G2S_GetBG0CharPtr(void);
void GXS_LoadBG0Char(u32 source, u32 destinationByteOffset, u32 byteCount)
{
    u32 base = G2S_GetBG0CharPtr();
    if (GXi_DmaId != -1 && byteCount > 0x30) {
        MI_DmaCopy32(GXi_DmaId, source, base + destinationByteOffset, byteCount);
        return;
    }
    MIi_CpuCopy32(source, base + destinationByteOffset, byteCount);
}
