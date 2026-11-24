#include "types.h"

extern void func_0200641c(void *);

void G3_LoadMtx43(void *p)
{
    *(vu32 *)0x4000400 = 0x17;
    func_0200641c(p);
}
