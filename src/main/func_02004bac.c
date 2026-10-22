#include "types.h"

extern void func_02006440(void *);

void func_02004bac(void *p)
{
    *(vu32 *)0x4000400 = 0x16;
    func_02006440(p);
}
