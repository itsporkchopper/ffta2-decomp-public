#include "types.h"

extern void WaitByLoop(u32);
extern s32 func_020069e0(u32, u32, u32, u32);

void func_02006900(u32 a, u32 b, u32 c, u32 d)
{
    if (func_020069e0(a, b, c, d) <= 0) {
        return;
    }
    do {
        WaitByLoop(0x400);
    } while (func_020069e0(a, b, c, d) > 0);
}
