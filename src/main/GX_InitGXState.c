#include "types.h"

typedef struct { u8 b0, b1, b2; u8 pad; } X;

extern u16 gGXState[];

void GX_InitGXState(void)
{
    u16 *p = gGXState;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    *(volatile u32 *)0x04000240 = 0;
    *(volatile u8 *)0x04000244 = 0;
    *(volatile u8 *)0x04000245 = 0;
    *(volatile u8 *)0x04000246 = 0;
    *(volatile u16 *)0x04000248 = 0;
}
