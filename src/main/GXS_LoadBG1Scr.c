#include "types.h"
extern s32 GXi_DmaId;
extern void MI_DmaCopy16(s32 h, u32 source, u32 destination, u32 size);
extern void MIi_CpuCopy16(u32 a, u32 b, u32 c);
extern u32 G2S_GetBG1ScrPtr(void);
void GXS_LoadBG1Scr(u32 source, u32 destinationOffset, u32 byteCount)
{
    u32 base = G2S_GetBG1ScrPtr();
    if (GXi_DmaId != -1 && byteCount > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, source, base + destinationOffset, byteCount);
        return;
    }
    MIi_CpuCopy16(source, base + destinationOffset, byteCount);
}
