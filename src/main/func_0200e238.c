#include "types.h"

typedef struct {
    u8 pad0[4];
    vu32 f4;
    u32 f8;
} T;

extern T gPowerManagementState;
extern s32 func_0200e008(void);
extern void PMi_SendPxiData(u32);
extern void func_0200e86c(u32, u32, u32, u32);

u32 func_0200e238(u32 a, u32 b)
{
    if (func_0200e008() == 0) {
        return 1;
    }
    gPowerManagementState.f4 = 0;
    PMi_SendPxiData(0x3006000);
    while (gPowerManagementState.f4 == 0) {
    }
    gPowerManagementState.f4 = 0;
    gPowerManagementState.f8 = 0;
    func_0200e86c(0, 2, 0, 1);
    PMi_SendPxiData((a & 0xff) | 0x6100 | 0x2000000);
    PMi_SendPxiData(0x1010000 | (u16)b);
    return 0;
}
