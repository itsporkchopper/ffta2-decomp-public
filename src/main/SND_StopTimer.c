#include "types.h"
extern void PushCommand_impl(u32, u32, u32, u32, u32);
extern void func_0200a558(u32);
void SND_StopTimer(u32 a, u32 b, u32 m, u32 d) {
    s32 i;
    u32 t = m;
    for (i = 0; i < 8 && t != 0; i++, t >>= 1) {
        if (t & 1) func_0200a558(i);
    }
    PushCommand_impl(0xd, a, b, m, d);
}
