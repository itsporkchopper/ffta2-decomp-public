#include "types.h"

typedef struct { u16 f0; u16 pad; s32 chan; } G;

extern G data_0211b980;
extern u16 data_0211e8e0[];

void func_02003500(void)
{
    u32 v = *(volatile u32 *)0x04000000;
    data_0211b980.f0 = 0;
    data_0211e8e0[0] = (v & 0x30000) >> 16;
    *(volatile u32 *)0x04000000 = v & ~0x30000;
}
