#include "types.h"
#pragma opt_strength_reduction off

typedef struct { u8 pad[0xc]; u16 f0c; u16 f0e; } G;
extern G data_02132bc4;
extern s32 data_02132bd8[];
extern u16 data_02132c00[];
extern void func_02009594(void *p, u32 v, u32 n);

void func_0210e378(void)
{
    s32 i;
    func_02009594(&data_02132bc4, 0, 0x50);
    data_02132bc4.f0c = 0x180;
    data_02132bc4.f0e = 0x60;
    i = 0;
    goto c;
b:
    data_02132bd8[i] = -1;
    data_02132c00[i] = -1;
    i++;
c:
    if (i < 10) goto b;
}
