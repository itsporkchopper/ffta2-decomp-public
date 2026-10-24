#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off

typedef struct {
    u32 w0[10];
    u16 h28;
    u16 h2a;
    u16 h2c;
    u16 h2e;
    u16 h30;
    u16 pad32;
    u32 w34;
    u32 w38;
    u8 b3c;
    u8 b3d;
    u8 b3e;
    u8 pad3f[0x12];
    u16 h52;
    u16 h54;
} G;

extern G data_021289e0;
extern u32 data_021289f0[];
extern u32 data_02128a00[];
extern void func_02009594(void *, u32, u32);

void func_02026ee0(void)
{
    s32 i;

    func_02009594(&data_021289e0, 0, 0x58);
    i = 0;
    goto c1;
b1:
    ((u32 *)&data_021289e0)[i] = 0;
    data_021289f0[i] = 0;
    i++;
c1:
    if (i < 4) goto b1;
    data_021289e0.h28 = 0xf;
    data_021289e0.h2a = 0xf;
    data_021289e0.h2c = 0xf;
    data_021289e0.h2e = 0;
    data_021289e0.h30 = 0;
    data_021289e0.w34 = 0;
    i = 0;
    goto c2;
b2:
    data_02128a00[i] = 0;
    i++;
c2:
    if (i < 2) goto b2;
    data_021289e0.w38 = 0;
    data_021289e0.b3c = 0;
    data_021289e0.b3d = 0;
    data_021289e0.b3e = 0;
    data_021289e0.h52 = 0x3c;
    data_021289e0.h54 = 4;
}
