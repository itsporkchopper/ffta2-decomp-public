#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u8 pad_c[0x5a]; u16 h96; u8 pad_d[4]; u32 f9c; } data_02132634;
extern struct { u32 f0, f4; } data_0211e87c;
extern u32 data_02132bd8[10];
extern s32 func_02057354(u32 a);

s32 func_0211198c(void)
{
    s32 i;
    if (data_0211e87c.f4 != -1) {
        if (func_02057354(data_0211e87c.f4) == 0) {
            return 0;
        }
    }
    if ((u32)data_02132634.h96 != -1) {
        if (func_02057354(data_02132634.h96) == 0) {
            return 0;
        }
    }
    i = 0;
    goto cond;
body:
    if (data_02132bd8[i] != -1) {
        if (func_02057354(data_02132bd8[i]) == 0) {
            return 0;
        }
    }
    i++;
cond:
    if (i < 10) goto body;
    return 1;
}
