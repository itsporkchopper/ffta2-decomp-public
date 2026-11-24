#include "types.h"

extern s32 GXi_DmaId;
extern void MI_DmaFill32Async(s32, u32, u32, u32, u32, u32);
extern void MI_DmaFill32(s32, u32, u32, u32);
extern void MIi_CpuClear32(u32, u32, u32);

void func_02004ffc(void)
{
    s32 i;
    if (GXi_DmaId != -1) {
        MI_DmaFill32Async(GXi_DmaId, 0x4000330, 0, 0x10, 0, 0);
        MI_DmaFill32(GXi_DmaId, 0x4000360, 0, 0x60);
    } else {
        MIi_CpuClear32(0, 0x4000330, 0x10);
        MIi_CpuClear32(0, 0x4000360, 0x60);
    }
    for (i = 0; i < 0x20; i++) {
        *(vu32 *)0x40004d0 = 0;
    }
}
