#include "types.h"

extern s32 GXi_DmaId;
extern void func_020090a0(s32, u32, u32, u32, u32, u32);
extern void func_02008ec4(s32, u32, u32, u32);
extern void MIi_CpuClear32(u32, u32, u32);

void func_02004ffc(void)
{
    s32 i;
    if (GXi_DmaId != -1) {
        func_020090a0(GXi_DmaId, 0x4000330, 0, 0x10, 0, 0);
        func_02008ec4(GXi_DmaId, 0x4000360, 0, 0x60);
    } else {
        MIi_CpuClear32(0, 0x4000330, 0x10);
        MIi_CpuClear32(0, 0x4000360, 0x60);
    }
    for (i = 0; i < 0x20; i++) {
        *(vu32 *)0x40004d0 = 0;
    }
}
