#include "types.h"

typedef struct { u16 f0; u16 pad; s32 chan; } G;

extern G data_0211b980;
extern u16 data_0211e8e0[];

void GX_SetGraphicsMode(u32 a, u32 b, u32 c)
{
    u32 f = data_0211b980.f0;
    u32 d = *(volatile u32 *)0x04000000;
    data_0211e8e0[0] = a;
    if (f == 0) {
        a = 0;
    }
    *(volatile u32 *)0x04000000 = b | ((d & 0xfff0fff0) | (a << 16)) | (c << 3);
    if (data_0211e8e0[0] == 0) {
        data_0211b980.f0 = 0;
    }
}
