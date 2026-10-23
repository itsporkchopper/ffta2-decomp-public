#include "types.h"
extern u32 func_020b4e18(u32, u32);
BOOL func_02065f28(u32 a)
{
    if (func_020b4e18(a, 6) == 0x9d || func_020b4e18(a, 6) == 0x9e || func_020b4e18(a, 6) == 0x9f
        || func_020b4e18(a, 6) == 0xa0 || func_020b4e18(a, 6) == 0xa1 || func_020b4e18(a, 6) == 0xa2) return 1;
    return 0;
}
