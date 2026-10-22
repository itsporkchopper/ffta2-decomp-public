#include "types.h"

extern s32 func_0200509c(u32 *);
extern s32 func_020050cc(u32 *);

void func_02004df8(void)
{
    u32 b;
    u32 a;
    *(vu32 *)0x4000600 |= 0x8000;
    while (func_0200509c(&b) != 0) {
    }
    while (func_020050cc(&a) != 0) {
    }
    *(vu32 *)0x4000440 = 3;
    *(vu32 *)0x4000454 = 0;
    *(vu32 *)0x4000440 = 0;
    if (a != 0) {
        *(vu32 *)0x4000448 = a;
    }
    *(vu32 *)0x4000454 = 0;
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000448 = b;
    *(vu32 *)0x4000454 = 0;
}
