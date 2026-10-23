#include "types.h"
extern u32 func_020b4e18(void *o, s32 k);
extern s32 func_02065ea8(void *o);
extern s32 func_02065ec4(void *o);
extern s32 func_02065fb4(void *o);
extern s32 func_02065d94(void *o);
extern u32 func_020b5278(u32 a, s32 k);
BOOL func_0205cac4(void *o)
{
    u32 p = func_020b4e18(o, 1);
    if (p == 0) return 1;
    if (func_02065ea8(o)) return 1;
    if (func_02065ec4(o)) return 1;
    if (func_02065fb4(o)) return 1;
    if (func_02065d94(o)) return 1;
    return (func_020b5278(p, 0x38) & 0x4000) != 0;
}
