#include "types.h"

extern u32 func_020b4e18(void *r, s32 id);

BOOL func_020b5254(void *r)
{
    return func_020b4e18(r, 0x29) == 0x36a;
}
