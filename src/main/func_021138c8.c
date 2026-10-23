#include "types.h"

extern void func_020c00d4(void *);

s32 func_021138c8(void)
{
    s32 b[4];
    s32 r;
    func_020c00d4(b);
    r = b[1];
    if (b[0] != 0x10000006) r = 0;
    return r;
}
