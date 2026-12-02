#include "types.h"

typedef struct { u8 b0, b1, b2; u8 pad; } X;

extern u16 gGXState[];

void GX_InitGXState(void)
{
    u16 *bankState = gGXState;
    bankState[0] = 0;
    bankState[1] = 0;
    bankState[2] = 0;
    bankState[3] = 0;
    bankState[4] = 0;
    bankState[5] = 0;
    bankState[6] = 0;
    bankState[7] = 0;
    bankState[8] = 0;
    bankState[9] = 0;
    bankState[10] = 0;
    bankState[11] = 0;
    bankState[12] = 0;
    *(volatile u32 *)0x04000240 = 0;
    *(volatile u8 *)0x04000244 = 0;
    *(volatile u8 *)0x04000245 = 0;
    *(volatile u8 *)0x04000246 = 0;
    *(volatile u16 *)0x04000248 = 0;
}
