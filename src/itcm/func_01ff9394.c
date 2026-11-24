#include "types.h"
extern u32 func_020047e8(void);
extern void func_02005820(u32 a, u32 b, u32 c);
extern void func_02008fb4(u32 a, u32 b, u32 c, u32 d);
extern void MIi_CpuClear16(u32 a, u32 b, u32 c);
extern s32 GXi_DmaId;
void func_01ff9394(s32 a, u32 b, u32 c)
{
    if (a == 0) {
        u32 r = func_020047e8();
        if (GXi_DmaId != -1 && c > 0x1c) {
            func_02008fb4(GXi_DmaId, r + b, 0, c);
        } else {
            MIi_CpuClear16(0, r + b, c);
        }
    } else {
        func_02005820(a, b, c);
    }
}
