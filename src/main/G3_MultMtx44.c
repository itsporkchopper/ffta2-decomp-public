#include "types.h"

extern void func_02006440(void *);

void G3_MultMtx44(void *p)
{
    *(vu32 *)0x4000400 = 0x18;
    func_02006440(p);
}
