#include "types.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void SaveMenu_SetEncodingSeed(s32 a);
extern u32 SaveMenu_NextEncodingByte(void);

typedef struct { u32 f0; u8 f4; u8 f5; s8 f6; s8 f7; u8 pad[0x24]; } E;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void SaveMenu_InitializeDirectoryBlock(u8 *p, s32 a, u8 b)
{
    s32 i;
    E *x;
    MI_CpuFill8(p, 0, 0xdc);
    i = 0;
    goto c;
b:
    x = (E *)(p + 0x2c + i * 0x2c);
    x->f4 = 0;
    x->f5 = 1;
    x->f6 = -1;
    x->f7 = -1;
    *(u32 *)(p + 0x2c + i * 0x2c) = 0x12345678;
    i++;
c:
    if (i < 4) goto b;
    p[0x30] = 1;
    p[0x31] = 0;
    *(s8 *)(p + 0x32) = a;
    p[0x33] = b;
    *(u32 *)(p + 4) = 1;
    *(u16 *)(p + 8) = 2;
    if (a != 2) *(s8 *)(p + 0xa) = a;
    SaveMenu_SetEncodingSeed(5);
    i = 0;
    goto c2;
b2:
    p[i + 0xc] = SaveMenu_NextEncodingByte();
    i++;
c2:
    if (i < 0x20) goto b2;
}
