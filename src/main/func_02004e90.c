#include "types.h"

extern s32 func_0200509c(u32 *);
extern s32 func_020050cc(u32 *);

void func_02004e90(void)
{
    u32 b;
    u32 a;
    vu32 *p;
    *(vu32 *)0x4000600 |= 0x8000;
    while (func_0200509c(&b) != 0) {
    }
    while (func_020050cc(&a) != 0) {
    }
    p = (vu32 *)0x4000440;
    p[0] = 3;
    p[5] = 0;
    p[0] = 0;
    if (a != 0) {
        p[2] = a;
    }
    p[0] = 2;
    p[2] = b;
    p[5] = 0;
}
