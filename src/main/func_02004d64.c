#include "types.h"

extern void func_02004e90(void);

void func_02004d64(void)
{
    while (*(vu32 *)0x4000600 & 0x8000000) {
    }
    *(vu32 *)0x4000600 |= 0x8000;
    *(vu16 *)0x4000060 |= 0x2000;
    *(vu16 *)0x4000060 |= 0x1000;
    func_02004e90();
    *(vu32 *)0x40004a4 = 0x1f0080;
    *(vu32 *)0x40004a8 = 0;
    *(vu32 *)0x40004ac = 0;
}
