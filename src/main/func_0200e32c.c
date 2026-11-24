#include "types.h"

typedef struct {
    u16 a;
    u16 pad;
    u32 p;
} R;

typedef struct {
    u8 pad0[0x1c];
    u32 f1c;
    u32 f20;
    u8 pad24[0x1c];
    R r[32];
} T;

extern T gPowerManagementState;
extern s32 func_0200e008(void);
extern void PMi_SendPxiData(u32);

u32 func_0200e32c(u32 a, u32 b, u32 c, u32 d)
{
    u32 x;
    if (func_0200e008() == 0) {
        return 1;
    }
    x = (a & 0xff) | 0x6500;
    gPowerManagementState.f1c = c;
    gPowerManagementState.f20 = d;
    gPowerManagementState.r[a].a = 0;
    gPowerManagementState.r[a].p = b;
    PMi_SendPxiData(x | 0x3000000);
    return 0;
}
