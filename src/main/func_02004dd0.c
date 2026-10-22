#include "types.h"

extern void func_0200514c(u32);

void func_02004dd0(void)
{
    func_0200514c(0x4000400);
    while (*(vu32 *)0x4000600 & 0x8000000) {
    }
}
