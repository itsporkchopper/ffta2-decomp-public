#include "types.h"
extern u32 func_020d0c50(u32 a);
extern void func_020d0c78(u32 a, u32 b);
void func_0210a534(s32 a, s32 on)
{
    u16 idx = (a >> 3) + 1 + 0x200;
    u8 r = func_020d0c50(idx);
    s32 ok;
    if (a != 0 && (u32)a < 0x19c) ok = 1; else ok = 0;
    if (ok == 0) return;
    if (on != 0) r |= 1 << (a & 7);
    else r &= ~(1 << (a & 7));
    func_020d0c78(idx, r);
}