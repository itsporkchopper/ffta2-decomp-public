#include "types.h"

extern struct { u8 pad[0x14]; u32 f14; } data_02132634;
extern u32 func_020b4e18(u32 a, u32 b);

u32 func_0210f8ec(void)
{
    u32 r = func_020b4e18(data_02132634.f14, 5);
    if (r >= 1 && r <= 7) return r - 1;
    return 7;
}
