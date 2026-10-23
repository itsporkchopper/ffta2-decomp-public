#include "types.h"

extern void func_0210cbe8(void *p, s32 a);

void func_0210cd6c(u8 *o, s32 a)
{
    if (o == 0) return;
    if (o[0x7c] != 0x13) return;
    func_0210cbe8(o, a);
}
