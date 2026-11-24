#include "types.h"
extern s32 GXi_DmaId;
extern void MI_DmaCopy32(s32 h, u32 a, u32 b, u32 c);
extern void MIi_CpuCopy32(u32 a, u32 b, u32 c);
extern u32 func_020048e0(void);
void func_020058e0(u32 a, u32 b, u32 c)
{
    u32 base = func_020048e0();
    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, base + b, c);
        return;
    }
    MIi_CpuCopy32(a, base + b, c);
}
