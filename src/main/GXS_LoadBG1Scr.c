#include "types.h"
extern s32 GXi_DmaId;
extern void MI_DmaCopy16(s32 h, u32 a, u32 b, u32 c);
extern void MIi_CpuCopy16(u32 a, u32 b, u32 c);
extern u32 G2S_GetBG1ScrPtr(void);
void GXS_LoadBG1Scr(u32 a, u32 b, u32 c)
{
    u32 base = G2S_GetBG1ScrPtr();
    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, base + b, c);
        return;
    }
    MIi_CpuCopy16(a, base + b, c);
}
