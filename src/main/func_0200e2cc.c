#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    u32 f1c;
    u32 f20;
} T;

extern T gPowerManagementState;
extern s32 func_0200e008(void);
extern void PMi_SendPxiData(u32);

u32 func_0200e2cc(u32 a, u32 b, u32 c)
{
    if (func_0200e008() == 0) {
        return 1;
    }
    gPowerManagementState.f1c = b;
    gPowerManagementState.f20 = c;
    PMi_SendPxiData(((a >> 16) & 0xff) | 0x6300 | 0x2000000);
    PMi_SendPxiData(0x1010000 | (u16)a);
    return 0;
}
