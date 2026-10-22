#include "types.h"

extern void func_02006440(void *);

void func_02004be4(void *p)
{
    *(vu32 *)0x4000400 = 0x18;
    func_02006440(p);
}
