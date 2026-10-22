#include "types.h"

extern u32 func_02002c30(void);

u32 func_02002b70(s32 a)
{
    if (a <= 0) {
        return 0;
    }
    *(volatile u16 *)0x040002b0 = 1;
    *(volatile u32 *)0x040002b8 = 0;
    *(volatile u32 *)0x040002bc = a;
    return func_02002c30();
}
