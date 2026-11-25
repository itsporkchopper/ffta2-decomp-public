#include "types.h"

extern s32 WmInitCore(s32 a, s32 b, s32 c);
extern u8 *gWirelessDriverState[];

s32 WM_Init(s32 a, s32 b)
{
    s32 r = WmInitCore(a, b, 0xf00);
    if (r != 0) return r;
    *(u16 *)(gWirelessDriverState[1] + 0x16) = 0;
    return r;
}
