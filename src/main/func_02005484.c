#include "types.h"
extern s32 GXi_DmaId;
extern void MI_DmaCopy32(s32 h, u32 a, u32 b, u32 c);
extern void MIi_CpuCopy32(u32 a, u32 b, u32 c);
void func_02005484(u32 a, u32 b, u32 c)
{
    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, b + 0x7000000, c);
        return;
    }
    MIi_CpuCopy32(a, b + 0x7000000, c);
}
