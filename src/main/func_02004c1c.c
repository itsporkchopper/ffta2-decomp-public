#include "types.h"

extern void func_02009528(void *, vu32 *);

void func_02004c1c(void *a, u32 *b)
{
    vu32 *r = (vu32 *)0x4000400;
    *r = 0x19;
    func_02009528(a, r);
    *(vu32 *)0x4000400 = b[0];
    *(vu32 *)0x4000400 = b[1];
    *(vu32 *)0x4000400 = b[2];
}
