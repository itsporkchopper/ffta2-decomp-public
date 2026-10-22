#include "types.h"
typedef struct { u16 f0; u16 pad; s32 chan; } G;
extern G data_0211b980;
extern u16 data_0211e8e0[];
void func_0200353c(void)
{
    u32 m;
    data_0211b980.f0 = 1;
    m = data_0211e8e0[0];
    if (m != 0) {
        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x30000) | (m << 16);
    } else {
        *(volatile u32 *)0x04000000 |= 0x10000;
    }
}
