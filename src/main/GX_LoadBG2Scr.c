#include "types.h"
extern s32 GXi_DmaId;
extern void MI_DmaCopy16(s32 h, u32 source, u32 destination, u32 size);
extern void MIi_CpuCopy16(u32 a, u32 b, u32 c);
extern u32 G2_GetBG2ScrPtr(void);
void GX_LoadBG2Scr(u32 source, u32 b, u32 c)
{
    u32 base = G2_GetBG2ScrPtr();
    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, source, base + b, c);
        return;
    }
    MIi_CpuCopy16(source, base + b, c);
}
