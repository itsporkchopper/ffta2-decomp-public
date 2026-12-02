#include "types.h"
extern s32 GXi_DmaId;
extern void MI_DmaCopy32(s32 h, u32 source, u32 destination, u32 size);
extern void MIi_CpuCopy32(u32 a, u32 b, u32 c);
extern u32 G2S_GetBG1CharPtr(void);
void GXS_LoadBG1Char(u32 source, u32 b, u32 c)
{
    u32 base = G2S_GetBG1CharPtr();
    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, source, base + b, c);
        return;
    }
    MIi_CpuCopy32(source, base + b, c);
}
