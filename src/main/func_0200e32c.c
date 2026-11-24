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

extern T data_02120a0c;
extern s32 func_0200e008(void);
extern void PMi_SendPxiData(u32);

u32 func_0200e32c(u32 a, u32 b, u32 c, u32 d)
{
    u32 x;
    if (func_0200e008() == 0) {
        return 1;
    }
    x = (a & 0xff) | 0x6500;
    data_02120a0c.f1c = c;
    data_02120a0c.f20 = d;
    data_02120a0c.r[a].a = 0;
    data_02120a0c.r[a].p = b;
    PMi_SendPxiData(x | 0x3000000);
    return 0;
}
