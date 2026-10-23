#include "types.h"
extern u32 func_020b4e18(u32, u32);
BOOL func_02065efc(u32 a)
{
    u32 v = func_020b4e18(a, 6);
    if (v != 0x89 && v != 0x8a && v != 0x88 && v != 0x82 && v != 0x84) goto no;
    return 1;
no:
    return 0;
}
